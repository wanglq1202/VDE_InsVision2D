#include "pch.h"
#include "InsBlobConnection.h"



static int contourAreazy(vector<Run>& runs,int label) {
	int area = 0;
	if (label == 1) {
		for (int i = 0; i < runs.size(); i++) {
			area += (runs[i].end - runs[i].start + 1);
		}
	}
	else {
		for (int i = 0; i < runs.size(); i++) {
			area += (runs[i].end - runs[i].start - 1);
		}
	}

	return area;
}


static double contourAreacv(contour& contour)
{
	int npoints = contour.contourlength;
	if (npoints == 0) {
		return 0.;
	}
	//
	double a00 = 0;
	ccInsPoint prev(contour.contour[npoints - 1]);

	for (int i = 0; i < npoints; i++)
	{
		ccInsPoint p(contour.contour[i]);
		a00 += (double)prev.X * p.Y - (double)prev.Y * p.X;
		prev = p;
	}

	a00 *= 0.5;
	return fabs(a00);
}






bool InsBlobConnectionVPro::CountArea() {

	//////【2.测试版本】
	//vector<double> AreasTemp;
	//for (int i = 0; i < Contours.size(); i++) {
	//	AreasTemp.push_back(contourAreazy(this->ContourRuns[i],this->ConnectivityLabels[i]));
	//}
	//this->Areas.clear();
	//for (int i = 0; i < Contours.size(); i++) {
	//	double area = 0;
	//	if (ConnectivityLabels[i] == 1) {
	//		area = AreasTemp[i];
	//		//如果当前轮廓为blob，需要减去子孔洞
	//		if (BlobsRelation.count(i) == 1) {
	//			vector<int> holeindexs = BlobsRelation.find(i)->second;
	//			if (holeindexs.size() > 0) {
	//				for (int j = 0; j < holeindexs.size(); j++) {
	//					area -= AreasTemp[holeindexs[j]];
	//				}
	//			}
	//		}
	//	}
	//	else {
	//		//如果当前轮廓为孔洞
	//		area = cv::contourArea(Contours[i]);
	//		if (HolesRelation.count(i) == 1) {
	//			vector<int> blobindexs = HolesRelation.find(i)->second;
	//			if (blobindexs.size() > 0) {
	//				for (int j = 0; j < blobindexs.size(); j++) {
	//					area -= AreasTemp[blobindexs[j]];
	//				}
	//			}
	//		}
	//	}
	//	Areas.push_back(area);
	//}
	//return true;




	//【基本稳定版本】
	this->Areas.clear();
	vector<double> AreasTemp = areaforcontours;
	//for (int i = 0; i < Contours.size(); i++) {
	//	AreasTemp.push_back(contourAreacv(Contours[i]));
	//}
	for (int i = 0; i < Contours.size(); i++) {
		double area = 0;
		if (ConnectivityLabels[i] == 1) {
			area = AreasTemp[i];
			//如果当前轮廓为blob，需要减去子孔洞
			if (BlobsRelation.count(i) == 1) {
				vector<int> holeindexs = BlobsRelation.find(i)->second;
				if (holeindexs.size() > 0) {
					for (int j = 0; j < holeindexs.size(); j++) {
						area -= AreasTemp[holeindexs[j]];
					}
				}
			}
		}
		else {
			//如果当前轮廓为孔洞
			area = AreasTemp[i];
			if (HolesRelation.count(i) == 1) {
				vector<int> blobindexs = HolesRelation.find(i)->second;
				if (blobindexs.size() > 0) {
					for (int j = 0; j < blobindexs.size(); j++) {
						area -= AreasTemp[blobindexs[j]];
					}
				}
			}
		}
		Areas.push_back(area);
	}
	return true;
}




bool InsBlobConnectionVPro::CountNumChildrens() {
	this->NumChildrens.clear();
	//
	for (int i = 0; i < Contours.size(); i++) {
		if (this->ConnectivityLabels[i] == true) {
			//当前为斑点
			if (this->BlobsRelation.count(i) == 1) {
				vector<int> childrenindexs = this->BlobsRelation.find(i)->second;
				this->NumChildrens.push_back(childrenindexs.size());
			}
			else {
				this->NumChildrens.push_back(0);
			}
		}
		else {
			//当前为孔
			if (this->HolesRelation.count(i) == 1) {
				vector<int> childrenindexs = this->HolesRelation.find(i)->second;
				this->NumChildrens.push_back(childrenindexs.size());
			}
			else {
				this->NumChildrens.push_back(0);
			}
		}
	}
	return true;
}










bool InsBlobConnectionVPro::CountCenter() {

	////【1】原始版本
	//int count = this->Contours.size();
	/////////////////////////////////////////////////【2】不考虑当前轮廓的blob属性
	//CenterMassXs.clear();
	//CenterMassYs.clear();
	////计算各个轮廓的质心
	//for (int i = 0; i < count; i++) {
	//	cv::RotatedRect rect_r = minAreaRect(Contours[i]);
	//	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
	//		CenterMassXs.push_back(rect_r.center.x);
	//		CenterMassYs.push_back(rect_r.center.y);
	//	}
	//	else {
	//		cv::Moments moment = cv::moments(Contours[i]);
	//		if (moment.m00 != 0) {
	//			CenterMassXs.push_back((moment.m10 / moment.m00));
	//			CenterMassYs.push_back((moment.m01 / moment.m00));
	//		}
	//		else {
	//		cv:Rect rect = boundingRect(Contours[i]);
	//			CenterMassXs.push_back(rect.x + double(rect.width / 2));
	//			CenterMassYs.push_back(rect.y + double(rect.height / 2));
	//		}
	//	}
	//	continue;
	//}
	//return true;








	////【1】原始版本
	int count = this->Contours.size();
	//
	this->CenterMassXs.resize(count);
	this->CenterMassYs.resize(count);
	//
	double m00, m10, m01;
	const vector<int>* vi = nullptr;
	int size, i,  i1, c;
	//计算各个轮廓的质心
	for (i = 0; i < count; i++) {
		m00 = 0.0;
		m10 = 0.0;
		m01 = 0.0;
		//
		for (i1 = 0; i1 < this->ContourRuns[i].size(); i1++) {
			//
			m00 += (this->ContourRuns[i][i1].end - this->ContourRuns[i][i1].start + 1);
			m01 += (this->ContourRuns[i][i1].end - this->ContourRuns[i][i1].start + 1)*this->ContourRuns[i][i1].rownum;
			for (c = this->ContourRuns[i][i1].start; c <= this->ContourRuns[i][i1].end; c++) {
				m10 += c;
			}
		}
		//
		if (ConnectivityLabels[i] == 1) {
			//如果当前轮廓为blob，需要减去子孔洞
			if (BlobsRelation.count(i) == 1) {
				vector<int> holeindexs = BlobsRelation.find(i)->second;
				if (holeindexs.size() > 0) {
					for (int j = 0; j < holeindexs.size(); j++) {
						for (i1 = 0; i1 < this->ContourRuns[holeindexs[j]].size(); i1++) {
							//
							m00 -= (this->ContourRuns[holeindexs[j]][i1].end - this->ContourRuns[holeindexs[j]][i1].start + 1);
							m01 -= (this->ContourRuns[holeindexs[j]][i1].end - this->ContourRuns[holeindexs[j]][i1].start + 1)*this->ContourRuns[holeindexs[j]][i1].rownum;
							for (c = this->ContourRuns[holeindexs[j]][i1].start; c <= this->ContourRuns[holeindexs[j]][i1].end; c++) {
								m10 -= c;
							}
						}
					}
				}
			}
		}
		else {
			//如果当前轮廓为孔洞
			if (HolesRelation.count(i) == 1) {
				vector<int> blobindexs = HolesRelation.find(i)->second;
				if (blobindexs.size() > 0) {
					for (int j = 0; j < blobindexs.size(); j++) {
						for (i1 = 0; i1 < this->ContourRuns[blobindexs[j]].size(); i1++) {
							//
							m00 -= (this->ContourRuns[blobindexs[j]][i1].end - this->ContourRuns[blobindexs[j]][i1].start + 1);
							m01 -= (this->ContourRuns[blobindexs[j]][i1].end - this->ContourRuns[blobindexs[j]][i1].start + 1)*this->ContourRuns[blobindexs[j]][i1].rownum;
							for (c = this->ContourRuns[blobindexs[j]][i1].start; c <= this->ContourRuns[blobindexs[j]][i1].end; c++) {
								m10 -= c;
							}
						}
					}
				}
			}
		}
		//
		this->CenterMassXs[i] = (m10 / m00);
		this->CenterMassYs[i] = (m01 / m00);
	}
	return true;











	//int count = this->Contours.size();
	//vector<double> CenterXsTemp, CenterYsTemp;
	//for (int i = 0; i < Contours.size(); i++) {
	//	cv::RotatedRect rect_r = minAreaRect(Contours[i]);
	//	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
	//		CenterXsTemp.push_back(rect_r.center.x);
	//		CenterYsTemp.push_back(rect_r.center.y);
	//	}
	//	else {
	//		cv::Moments moment = cv::moments(Contours[i]);
	//		if (moment.m00 != 0) {
	//			CenterXsTemp.push_back((moment.m10 / moment.m00));
	//			CenterYsTemp.push_back((moment.m01 / moment.m00));
	//		}
	//		else {
	//		cv:Rect rect = boundingRect(Contours[i]);
	//			CenterXsTemp.push_back(rect.x + double(rect.width / 2));
	//			CenterYsTemp.push_back(rect.y + double(rect.height / 2));
	//		}
	//	}
	//	continue;
	//}
	/////////////////////////////////////////////////【2】不考虑当前轮廓的blob属性
	//CenterMassXs.clear();
	//CenterMassYs.clear();
	////计算各个轮廓的质心
	//for (int i = 0; i < Contours.size(); i++) {
	//	double centerx = 0;
	//	double centery = 0;
	//	if (ConnectivityLabels[i] == 1) {
	//		centerx = CenterXsTemp[i];
	//		centery = CenterYsTemp[i];
	//		//如果当前轮廓为blob，需要减去子孔洞
	//		if (BlobsRelation.count(i) == 1) {
	//			vector<int> holeindexs = BlobsRelation.find(i)->second;
	//			if (holeindexs.size() > 0) {
	//				for (int j = 0; j < holeindexs.size(); j++) {
	//					centerx -= CenterXsTemp[holeindexs[j]];
	//					centery -= CenterYsTemp[holeindexs[j]];
	//				}
	//			}
	//		}
	//	}
	//	else {
	//		//如果当前轮廓为孔洞
	//		centerx = CenterXsTemp[i];
	//		centery = CenterYsTemp[i];
	//		if (HolesRelation.count(i) == 1) {
	//			vector<int> blobindexs = HolesRelation.find(i)->second;
	//			if (blobindexs.size() > 0) {
	//				for (int j = 0; j < blobindexs.size(); j++) {
	//					centerx -= CenterXsTemp[blobindexs[j]];
	//					centery -= CenterYsTemp[blobindexs[j]];
	//				}
	//			}
	//		}
	//	}
	//	CenterMassXs.push_back(centerx);
	//	CenterMassYs.push_back(centery);
	//}
	//return true;





}



bool InsBlobConnectionVPro::CountPerimeter() {
	this->Perimeters.clear();


	//for (int i = 0; i < this->Contoursbounding.size(); i++) {
	//	this->Perimeters.push_back(cv::arcLength(this->Contoursbounding[i],1));
	//}
	//return true;





	//【原算法】
	this->Perimeters.clear();
	for (int i = 0; i < this->Contoursbounding.size(); i++) {
		double pere_temp = 0;
		int j = 0;
		for (; j < this->Contoursbounding[i].contourlength-1; j++) {
			pere_temp += insmathobject.distancepointpoint(this->Contoursbounding[i].contour[j].X, this->Contoursbounding[i].contour[j].Y,
				this->Contoursbounding[i].contour[j + 1].X,	this->Contoursbounding[i].contour[j+1].Y);
		
		}
		pere_temp += insmathobject.distancepointpoint(this->Contoursbounding[i].contour[0].X, this->Contoursbounding[i].contour[0].Y,
			this->Contoursbounding[i].contour[j-1].X, this->Contoursbounding[i].contour[j-1].Y);
		this->Perimeters.push_back(pere_temp);
	}

	return true;
}







bool InsBlobConnectionVPro::CountCircularityRMS() {
	this->ACircularityRMSs.clear();
	//
	double area = 0, len = 0, circularity = 0;
	this->CountCenter();
	//Area();
	for (int i = 0; i < this->Contours.size(); i++) {
		area = this->Areas[i];
		//[2]计算连通域的质心
		cv::Point2d center(this->CenterMassXs[i], this->CenterMassYs[i]);
		//[3]计算连通域上到质心最远的点的距离
		double dist = 0;
		for (int j = 0; j < this->Contours[i].contourlength; j++) {
			double dtemp = insmathobject.distancepointpoint(this->Contours[i].contour[j].X, this->Contours[i].contour[j].Y, center.x, center.y);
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



bool InsBlobConnectionVPro::CountCircularity() {
	this->ACircularitys.clear();
	//
	CountArea();
	if (this->Perimeters.size() != this->Contours.size()) {
		CountPerimeter();
	}
	//
	for (int i = 0; i < this->Contours.size(); i++) {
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




static cv::Rect pointSetBoundingRect(contour& points)
{
	int npoints = points.contourlength;
	CV_Assert(npoints >= 0);

	int  xmin = 0, ymin = 0, xmax = -1, ymax = -1, i;

	if (npoints == 0)
		return cv::Rect();


	ccInsPoint pt = points.contour[0];

	xmin = xmax = pt.X;
	ymin = ymax = pt.Y;

	for (i = 1; i < npoints; i++)
	{
		pt = points.contour[i];

		if (xmin > pt.X)
			xmin = pt.X;

		if (xmax < pt.X)
			xmax = pt.X;

		if (ymin > pt.Y)
			ymin = pt.Y;

		if (ymax < pt.Y)
			ymax = pt.Y;
	}

	return cv::Rect(xmin, ymin, xmax - xmin + 1, ymax - ymin + 1);
}






bool InsBlobConnectionVPro::CountImageBoundingbox() {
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
	//计算各个轮廓的最小外接矩形
	for (int i = 0; i < Contours.size(); i++) {
		cv::Rect rect = pointSetBoundingRect(Contours[i]);
		ImageBoundingBoxes.push_back(rect);
		//
		ImageBoundCenterXs.push_back(rect.x + 0.5*rect.width);
		ImageBoundCenterYs.push_back(rect.y + 0.5*rect.height);
		ImageBoundMinXs.push_back(rect.x);
		ImageBoundMaxXs.push_back(rect.x + rect.width);
		ImageBoundMinYs.push_back(rect.y);
		ImageBoundMaxYs.push_back(rect.y + rect.height);
		ImageBoundWidths.push_back(rect.width);
		ImageBoundHeights.push_back(rect.height);
		ImageBoundAspects.push_back(rect.height / rect.width);
	}
	return true;
}




bool InsBlobConnectionVPro::CountMinAreaBoundingbox() {
	MinAreaBoundingBoxes.clear();
	MinAreaBoundCenterXs.clear();
	MinAreaBoundCenterYs.clear();
	MinAreaBoundWidths.clear();
	MinAreaBoundHeights.clear();
	MinAreaBoundAspects.clear();
	//
	for (int i = 0; i < this->Contours.size(); i++) {
		cv::RotatedRect rect;
		if (this->ImageBoundHeights[i] < 1.1 || this->ImageBoundWidths[i] < 1.1) {
			rect.angle = 0;
			rect.center.x = this->CenterMassXs[i];
			rect.center.y = this->CenterMassYs[i];
			rect.size.height = this->ImageBoundHeights[i];
			rect.size.width = this->ImageBoundWidths[i];

		}
		else {
			minarearotatedrectmobj.run(this->Contours[i].contour, this->Contours[i].contourlength,rect);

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
		MinAreaBoundAspects.push_back(rect.size.height / rect.size.width);
	}

	return true;
}






bool InsBlobConnectionVPro::CountPrincipalBoundingbox() {
	PrincipalBoundingBoxes.clear();
	PrincipalBoundCenterXs.clear();
	PrincipalBoundCenterYs.clear();
	PrincipalBoundWidths.clear();
	PrincipalBoundHeights.clear();
	PrincipalBoundAspects.clear();
	Angles.clear();
	//
	for (int i = 0; i < this->Contours.size(); i++) {
		cv::RotatedRect rect;
		principalrotatedrectobj.run(this->Contours[i].contour, this->Contours[i].contourlength, rect);
		//
		rect.angle = insmathobject.normalizeAngle_halfPI(DEG2RAD(rect.angle));
		this->PrincipalBoundingBoxes.push_back(rect);
		//
		PrincipalBoundCenterXs.push_back(rect.center.x);
		PrincipalBoundCenterYs.push_back(rect.center.y);
		PrincipalBoundWidths.push_back(rect.size.width);
		PrincipalBoundHeights.push_back(rect.size.height);
		PrincipalBoundAspects.push_back(rect.size.height / rect.size.width);
		Angles.push_back(rect.angle);
	}

	return true;
}




bool InsBlobConnectionVPro::CountBoundingbox() {
	BoundingBoxes.clear();
	BoundCenterXs.clear();
	BoundCenterYs.clear();
	BoundWidths.clear();
	BoundHeights.clear();
	BoundAspects.clear();
	//
	for (int i = 0; i < this->Contours.size(); i++) {
		//指定角度this->angleBoundingbox
		cv::RotatedRect rect;
		anglerotatedrectobj .run(this->Contours[i].contour, this->Contours[i].contourlength, this->angleBoundingbox, rect);
		//
		rect.angle = DEG2RAD(rect.angle);
		this->BoundingBoxes.push_back(rect);
		//
		BoundCenterXs.push_back(rect.center.x);
		BoundCenterYs.push_back(rect.center.y);
		BoundWidths.push_back(rect.size.width);
		BoundHeights.push_back(rect.size.height);
		BoundAspects.push_back(rect.size.height / rect.size.width);
	}

	return true;
}






static cv::Moments computeMoments(const contour& points) {
	// 初始化各阶段矩
	cv::Moments m;
	int x, y;

	// 遍历点集，累加矩
	for (int i = 0; i < points.contourlength;i++) {
		x = points.contour[i].X;
		y = points.contour[i].Y;
		
		m.m00 += 1; // 零阶矩
		m.m10 += x; // 一阶矩 x
		m.m01 += y; // 一阶矩 y
		m.m20 += x * x; // 二阶矩 xx
		m.m11 += x * y; // 二阶矩 xy
		m.m02 += y * y; // 二阶矩 yy
		// 如果有更高阶段的矩，继续累加
	}

	return m;
}



bool InsBlobConnectionVPro::CountInertiaFeatures() {
	this->InertiaXs.clear();
	this->InertiaYs.clear();
	this->InertiaMins.clear();
	this->InertiaMaxs.clear();
	this->Elongations.clear();
	//
	this->CountCenter();
	const vector<int>* vi = nullptr;
	//
	for (int i = 0; i < this->Contours.size(); i++) {

		//
		double centroidX = this->CenterMassXs[i];
		double centroidY = this->CenterMassYs[i];
		////计算图像矩
		cv::Moments moments = computeMoments(this->Contours[i]);
		double M20 = moments.m20;
		double M02 = moments.m02;
		double M11 = moments.m11;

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
		this->Elongations.push_back(inertiaMax / inertiaMin);
	}
	return true;
}
