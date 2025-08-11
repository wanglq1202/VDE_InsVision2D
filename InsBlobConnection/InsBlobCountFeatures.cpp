#include "pch.h"
#include "InsBlobConnection.h"


bool InsBlobConnection::CountArea() {
	int count = this->connectionsMinAreaConfine.size();
	this->Areas.resize(count);
	//
	for (int i = 0; i < count;i++) {
		this->Areas[i] = this->connectionsMinAreaConfine[i].area;
	}
	return true;
}



bool InsBlobConnection::CountNumHoles() {
	if (this->IfCountContours==0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	this->NumHoles.clear();
	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
		this->NumHoles.push_back(this->contoursMinAreaConfine[i].contoursinsidenum);
	}
	return true;
}




bool InsBlobConnection::CountCenter() {
	int count = this->connectionsMinAreaConfine.size();
	//
	//this->Centers.resize(count);
	this->CenterMassXs.resize(count);
	this->CenterMassYs.resize(count);
	//
	//this->countcenters(this->connectionsMinAreaConfine, this->Centers);

	double m00, m10, m01;
	const vector<int>* vi = nullptr;
	int size, i, r, i1, c;
	int elementrowstart, elementrowend;
	int colstart,colend;
	//计算各个轮廓的质心
	for (i = 0; i < count; i++) {
		m00 = 0.0;
		m10 = 0.0;
		m01 = 0.0;
		Region element = this->connectionsMinAreaConfine[i];
		elementrowstart = element.rowstart;
		elementrowend = element.rowend;
		//
		for (r = elementrowstart; r <= elementrowend; r++) {
			vi = &element.col_informations[r - elementrowstart];
			size = vi->size();
			for (i1 = 0; i1 < size; i1 += 2) {
				//
				colstart = (*vi)[i1];
				colend = (*vi)[i1 + 1];
				//
				m00 += (colend - colstart + 1);
				m01 += (colend - colstart + 1)*r;
				for (c = colstart; c <= colend; c++) {
					m10 += c;
				}
			}
		}
		//this->Centers[i] = cv::Point2d((m10 / m00) + 0.5, (m01 / m00) + 0.5);
		this->CenterMassXs[i] = (m10 / m00);
		this->CenterMassYs[i] = (m01 / m00);
	}
	return true;
}



bool InsBlobConnection::CountPerimeter() {
	if (this->IfCountContours == 0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	this->Perimeters.clear();

	////【原始算法】
	//for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
	//	vector<cv::Point> contour(this->contoursMinAreaConfine[i].contouroutside.contourlength);
	//	for (int j = 0; j < this->contoursMinAreaConfine[i].contouroutside.contourlength;j++) {
	//		contour[j] = cv::Point(this->contoursMinAreaConfine[i].contouroutside.contourx[j], this->contoursMinAreaConfine[i].contouroutside.contoury[j]);
	//	}
	//	//
	//	if (contour.size() > 1 && contour.back() == contour.front()) {
	//		contour.pop_back();
	//	}
	//	//
	//	if (contour.size()==1) {
	//		this->Perimeters.push_back(1);
	//	}
	//	else {
	//		this->Perimeters.push_back(arcLength(contour, 0));
	//	}
	//}


	//【更新后算法】
	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
		//vector<cv::Point> contour(this->contoursMinAreaConfine[i].contouroutside.contourlength);
		//for (int j = 0; j < this->contoursMinAreaConfine[i].contouroutside.contourlength; j++) {
		//	contour[j] = cv::Point(this->contoursMinAreaConfine[i].contouroutside.contourx[j], this->contoursMinAreaConfine[i].contouroutside.contoury[j]);
		//}

		double pere_temp = 0;
		int j = 0;
		for (; j < this->contoursMinAreaConfine[i].contouroutside.contourlength-1; j++) {
			pere_temp += insmathobject.distancepointpoint(this->contoursMinAreaConfine[i].contouroutside.contour[j].X, this->contoursMinAreaConfine[i].contouroutside.contour[j].Y,
				this->contoursMinAreaConfine[i].contouroutside.contour[j+1].X, this->contoursMinAreaConfine[i].contouroutside.contour[j+1].Y);
		
		}
		pere_temp += insmathobject.distancepointpoint(this->contoursMinAreaConfine[i].contouroutside.contour[0].X, this->contoursMinAreaConfine[i].contouroutside.contour[0].Y,
			this->contoursMinAreaConfine[i].contouroutside.contour[j-1].X, this->contoursMinAreaConfine[i].contouroutside.contour[j-1].Y);
		this->Perimeters.push_back(pere_temp);
	}

	return true;
}


//问题点：this->contoursMinAreaConfine[i].contouroutside中记录的点是特征点，实际上应该用轮廓上的所有点参与计算
bool InsBlobConnection::CountCircularityRMS() {
	if (this->IfCountContours == 0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	this->ACircularityRMSs.clear();
	//
	double area = 0, len = 0, circularity = 0;
	this->CountCenter();
	//Area();
	for (int i = 0; i < this->connectionsMinAreaConfine.size(); i++) {
		area = this->Areas[i];
		//[2]计算连通域的质心
		cv::Point2d center(this->CenterMassXs[i], this->CenterMassYs[i]);
		//[3]计算连通域上到质心最远的点的距离
		double dist = 0;
		for (int j = 0; j < this->contoursMinAreaConfine[i].contouroutside.contourlength; j++) {
			double dtemp = insmathobject.distancepointpoint(cv::Point(this->contoursMinAreaConfine[i].contouroutside.contour[j].X, this->contoursMinAreaConfine[i].contouroutside.contour[j].Y), center);
			if (dtemp > dist) {
				dist = dtemp;
			}
		}
		//[4]计算圆度
		if (dist > 0) {
			this->ACircularityRMSs.push_back(area / (3.14159265758*dist*dist));
		}
		else {
			this->ACircularityRMSs.push_back(0);
		}
	}
	return true;
}



bool InsBlobConnection::CountCircularity() {
	this->ACircularitys.clear();
	//
	CountArea();
	if (this->Perimeters.size() != this->connectionsMinAreaConfine.size()) {
		CountPerimeter();
	}
	//
	for (int i = 0; i < this->connectionsMinAreaConfine.size(); i++) {
		if (this->Areas[i] < 1e-10) {
			ACircularitys.push_back(0.0);
		}
		else {
			double area = this->Areas[i];
			double perimeter = this->Perimeters[i];
			if (perimeter < 1e-10) {
				ACircularitys.push_back(0.0);
			}
			else {
				double circularity = min(1.0, max(0.0, (4 * PI * area) / (perimeter * perimeter)));
				ACircularitys.push_back(circularity);
			}
		}
	}
	return true;
}




bool InsBlobConnection::CountImageBoundingbox() {
	this->ImageBoundingBoxes.clear();
	this->ImageBoundCenterXs.clear();
	this->ImageBoundCenterYs.clear();
	this->ImageBoundMinXs.clear();
	this->ImageBoundMaxXs.clear();
	this->ImageBoundMinYs.clear();
	this->ImageBoundMaxYs.clear();
	this->ImageBoundWidths.clear();
	this->ImageBoundHeights.clear();
	this->ImageBoundAspects.clear();
	//
	this->countimageboundingboxes(this->connectionsMinAreaConfine, this->ImageBoundingBoxes);
	for (int i = 0; i < this->ImageBoundingBoxes.size(); i++) {
		cv::Rect rect = this->ImageBoundingBoxes[i];
		//
		ImageBoundCenterXs.push_back(rect.x + 0.5*rect.width);
		ImageBoundCenterYs.push_back(rect.y + 0.5*rect.height);
		ImageBoundMinXs.push_back(rect.x);
		ImageBoundMaxXs.push_back(rect.x + rect.width);
		ImageBoundMinYs.push_back(rect.y);
		ImageBoundMaxYs.push_back(rect.y + rect.height);
		ImageBoundWidths.push_back(rect.width);
		ImageBoundHeights.push_back(rect.height);
		ImageBoundAspects.push_back(1.0*rect.height / rect.width);
	}
	return true;
}


//用主轴外接矩形代替minarea，临时处理blob崩溃

//bool InsBlobConnection::CountMinAreaBoundingbox() {
//	MinAreaBoundingBoxes.clear();
//	MinAreaBoundCenterXs.clear();
//	MinAreaBoundCenterYs.clear();
//	MinAreaBoundWidths.clear();
//	MinAreaBoundHeights.clear();
//	MinAreaBoundAspects.clear();
//	if (this->IfCountContours == 0) {
//		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
//		this->IfCountContours = 1;
//	}
//	//
//	if (this->ImageBoundingBoxes.size()!= this->contoursMinAreaConfine.size()) {
//		this->CountImageBoundingbox();
//	}
//	//
//	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
//		RotatedRect rect;
//		if (this->ImageBoundHeights[i]<1.1 || this->ImageBoundWidths[i] < 1.1) {
//			rect.angle = 0;
//			rect.center.x = this->CenterMassXs[i];
//			rect.center.y = this->CenterMassYs[i];
//			rect.size.height = this->ImageBoundHeights[i];
//			rect.size.width = this->ImageBoundWidths[i];
//		}
//		else {
//			//minarearotatedrectmobj.run(this->contoursMinAreaConfine[i].contouroutside.contourx, this->contoursMinAreaConfine[i].contouroutside.contoury,
//			//	this->contoursMinAreaConfine[i].contouroutside.contourlength, rect);
//
//			principalrotatedrectobj.run(this->contoursMinAreaConfine[i].contouroutside.contourx, this->contoursMinAreaConfine[i].contouroutside.contoury,
//				this->contoursMinAreaConfine[i].contouroutside.contourlength, rect);
//
//		}
//		rect.size.height++;
//		rect.size.width++;
//		
//		//
//		rect.angle = DEG2RAD(rect.angle);
//		this->MinAreaBoundingBoxes.push_back(rect);
//		MinAreaBoundCenterXs.push_back(rect.center.x);
//		MinAreaBoundCenterYs.push_back(rect.center.y);
//		MinAreaBoundWidths.push_back(rect.size.width);
//		MinAreaBoundHeights.push_back(rect.size.height);
//		MinAreaBoundAspects.push_back(rect.size.height/ rect.size.width);
//	}
//
//	return true;
//}




bool InsBlobConnection::CountMinAreaBoundingbox() {
	MinAreaBoundingBoxes.clear();
	MinAreaBoundCenterXs.clear();
	MinAreaBoundCenterYs.clear();
	MinAreaBoundWidths.clear();
	MinAreaBoundHeights.clear();
	MinAreaBoundAspects.clear();
	if (this->IfCountContours == 0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	//
	if (this->ImageBoundingBoxes.size() != this->contoursMinAreaConfine.size()) {
		this->CountImageBoundingbox();
	}
	//
	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
		cv::RotatedRect rect;
		if (this->ImageBoundHeights[i] < 1.1 || this->ImageBoundWidths[i] < 1.1) {
			rect.angle = 0;
			rect.center.x = this->CenterMassXs[i];
			rect.center.y = this->CenterMassYs[i];
			rect.size.height = this->ImageBoundHeights[i];
			rect.size.width = this->ImageBoundWidths[i];

		}
		else {
			minarearotatedrectmobj.run(this->contoursMinAreaConfine[i].contouroutside.contour,this->contoursMinAreaConfine[i].contouroutside.contourlength, rect);

			//principalrotatedrectobj.run(this->contoursMinAreaConfine[i].contouroutside.contourx, this->contoursMinAreaConfine[i].contouroutside.contoury,
			//	this->contoursMinAreaConfine[i].contouroutside.contourlength, rect);

		}
		//rect.size.height++;
		//rect.size.width++;

		//
		rect.angle = DEG2RAD(rect.angle);
		this->MinAreaBoundingBoxes.push_back(rect);
		MinAreaBoundCenterXs.push_back(rect.center.x);
		MinAreaBoundCenterYs.push_back(rect.center.y);
		MinAreaBoundWidths.push_back(rect.size.width);
		MinAreaBoundHeights.push_back(rect.size.height);
		MinAreaBoundAspects.push_back(1.0*rect.size.height / rect.size.width);
	}

	return true;
}






bool InsBlobConnection::CountPrincipalBoundingbox() {
	PrincipalBoundingBoxes.clear();
	PrincipalBoundCenterXs.clear();
	PrincipalBoundCenterYs.clear();
	PrincipalBoundWidths.clear();
	PrincipalBoundHeights.clear();
	PrincipalBoundAspects.clear();
	Angles.clear();
	if (this->IfCountContours == 0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	//
	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
		cv::RotatedRect rect;
		principalrotatedrectobj.run(this->contoursMinAreaConfine[i].contouroutside.contour,
			this->contoursMinAreaConfine[i].contouroutside.contourlength, rect);
		//
		rect.angle = insmathobject.normalizeAngle_halfPI(DEG2RAD(rect.angle));
		this->PrincipalBoundingBoxes.push_back(rect);
		//
		PrincipalBoundCenterXs.push_back(rect.center.x);
		PrincipalBoundCenterYs.push_back(rect.center.y);
		PrincipalBoundWidths.push_back(rect.size.width);
		PrincipalBoundHeights.push_back(rect.size.height);
		PrincipalBoundAspects.push_back(1.0*rect.size.height / rect.size.width);
		Angles.push_back(rect.angle);
	}

	return true;
}




bool InsBlobConnection::CountBoundingbox() {
	BoundingBoxes.clear();
	BoundCenterXs.clear();
	BoundCenterYs.clear();
	BoundWidths.clear();
	BoundHeights.clear();
	BoundAspects.clear();
	if (this->IfCountContours == 0) {
		getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		this->IfCountContours = 1;
	}
	//
	for (int i = 0; i < this->contoursMinAreaConfine.size(); i++) {
		//指定角度this->angleBoundingbox
		cv::RotatedRect rect;
		anglerotatedrectobj .run(this->contoursMinAreaConfine[i].contouroutside.contour,this->contoursMinAreaConfine[i].contouroutside.contourlength,this->angleBoundingbox, rect);
		//
		rect.angle = DEG2RAD(rect.angle);
		this->BoundingBoxes.push_back(rect);
		//
		BoundCenterXs.push_back(rect.center.x);
		BoundCenterYs.push_back(rect.center.y);
		BoundWidths.push_back(rect.size.width);
		BoundHeights.push_back(rect.size.height);
		BoundAspects.push_back(1.0*rect.size.height / rect.size.width);
	}

	return true;
}










bool InsBlobConnection::CountInertiaFeatures() {
	this->InertiaXs.clear();
	this->InertiaYs.clear();
	this->InertiaMins.clear();
	this->InertiaMaxs.clear();
	this->Elongations.clear();
	//
	this->CountCenter();
	const vector<int>* vi = nullptr;
	//
	for (int i = 0; i < this->connectionsMinAreaConfine.size(); i++) {
		double M20 = 0.0;
		double M02 = 0.0;
		double M11 = 0.0;
		//
		double centroidX = this->CenterMassXs[i];
		double centroidY = this->CenterMassYs[i];
		//计算图像矩
		for (int r = this->connectionsMinAreaConfine[i].rowstart; r <= this->connectionsMinAreaConfine[i].rowend; r++) {
			vi = &this->connectionsMinAreaConfine[i].col_informations[r - this->connectionsMinAreaConfine[i].rowstart];
			for (int i = 0; i < vi->size(); i += 2) {
				for (int c = (*vi)[i]; c <= (*vi)[i + 1]; c++) {
					M20 += (c - centroidX) * (c - centroidX);
					M02 += (r - centroidY) * (r - centroidY);
					M11 += (c - centroidX) * (r - centroidY);
				}
			}
		}


		//计算对象的惯性矩
		double inertiaMin = (M20 + M02 - std::sqrt(std::pow(M20 - M02, 2) + 4 * std::pow(M11, 2))) / 2;
		double inertiaMax = (M20 + M02 + std::sqrt(std::pow(M20 - M02, 2) + 4 * std::pow(M11, 2))) / 2;

		InertiaMins.push_back(inertiaMin);
		InertiaMaxs.push_back(inertiaMax);

		//计算对象的方向
		double theta = 0.5 * std::atan2(2 * M11, M20 - M02);

		//计算 Inertiax 和 Inertiay
		this->InertiaXs.push_back(inertiaMin * std::cos(theta));
		this->InertiaYs.push_back(inertiaMin * std::sin(theta));

		//
		this->Elongations.push_back(1.0*inertiaMax / inertiaMin);
	}
	return true;
}
