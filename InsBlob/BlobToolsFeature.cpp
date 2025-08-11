#include "pch.h"
#include"BlobTools.h"




//【属性1】返回轮廓的面积
bool InsBlob::CountArea() {
	////【1.原始版本】
	//Areas.clear();
	////计算各个轮廓的面积
	//for (int i = 0; i < Contours.size(); i++) {
	//	double area = 0;
	//	if (ConnectivityLabels[i] == 1) {
	//		area = ThisContourArea_Blob(Contours[i]);
	//		//如果当前轮廓为blob，需要减去子孔洞
	//		if (BlobsRelation.count(i) == 1) {
	//			vector<int> holeindexs = BlobsRelation.find(i)->second;
	//			if (holeindexs.size() > 0) {
	//				for (int j = 0; j < holeindexs.size(); j++) {
	//					area -= ThisContourArea_Hole(ContoursOri[holeindexs[j]]);
	//				}
	//			}
	//		}
	//	}
	//	else {
	//		//如果当前轮廓为孔洞
	//		area = ThisContourArea_Hole(Contours[i]);
	//		if (HolesRelation.count(i) == 1) {
	//			vector<int> blobindexs = HolesRelation.find(i)->second;
	//			if (blobindexs.size() > 0) {
	//				for (int j = 0; j < blobindexs.size(); j++) {
	//					area -= ThisContourArea_Blob(ContoursOri[blobindexs[j]]);
	//				}
	//			}
	//		}
	//	}
	//	Areas.push_back(area);
	//}
	//return true;



	//【2.新版本】
	vector<double> AreasTemp;
	for (int i = 0; i < Contours.size(); i++) {
		if (ConnectivityLabels[i] == 1) {
			AreasTemp.push_back(ThisContourArea_Blob(Contours[i]));
		}
		else {
			AreasTemp.push_back(ThisContourArea_Hole(Contours[i]));
		}
	}
	//
	this->Areas.clear();
	//计算各个轮廓的面积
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
			area = ThisContourArea_Hole(Contours[i]);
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




//【属性2】计算retangle1
bool InsBlob::CountSmallestRectangle1() {
	Rectangle1s.clear();
	//
	ImageBoundCenterXs.clear();
    ImageBoundCenterYs.clear();
	ImageBoundMinXs.clear();
	ImageBoundMaxXs.clear();
	ImageBoundMinYs.clear();
 	ImageBoundMaxYs.clear();
	ImageBoundWidths.clear();
	ImageBoundHeights.clear();
 	ImageBoundAspects.clear();
	//计算各个轮廓的最小外接矩形
	for (int i = 0; i < Contours.size(); i++) {
		Rect rect = boundingRect(Contours[i]);
		Rectangle1s.push_back(rect);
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


//【属性3】计算retangle2
bool InsBlob::CountSmallestRectangle2() {
	Rectangle2s.clear();
	//
	BoundCenterXs.clear();
	BoundCenterYs.clear();
	BoundWidths.clear();
	BoundHeights.clear();
	BoundAspects.clear();
	//计算各个轮廓的最小外接矩形
	for (int i = 0; i < Contours.size(); i++) {
		RotatedRect rect = minAreaRect(Contours[i]);
		//矫正矩形
		if ((rect.size.width / rect.size.height) < 1) {
			double w = rect.size.width;
			rect.size.width = rect.size.height;
			rect.size.height = w;
			rect.angle = 90 + rect.angle;//正数，逆时针旋转
		}
		Rectangle2s.push_back(rect);
		//
		BoundCenterXs.push_back(rect.center.x);
		BoundCenterYs.push_back(rect.center.y);
		BoundWidths.push_back(rect.size.width);
		BoundHeights.push_back(rect.size.height);
		BoundAspects.push_back(DEG2RAD(rect.angle));
	}
	return true;
}


//【属性4】计算质心
bool InsBlob::CountCenter() {
	///////////////////////////////////////////////【1】考虑当前轮廓的blob属性

	//Centers.clear();
	//RowCenters.clear();
	//ColumnCenters.clear();
	////计算各个轮廓的质心
	//for (int i = 0; i < Contours.size(); i++) {
	//	//判断当前轮廓有没有子轮廓
	//	//[1]无子轮廓
	//	if (Hierarchy[i][2] == -1) {
	//		cv::Moments moment = cv::moments(Contours[i]);
	//		if (moment.m00 != 0) {
	//			Centers.push_back(cv::Point2d((moment.m10 / moment.m00), (moment.m01 / moment.m00)));
	//			RowCenters.push_back((moment.m01 / moment.m00));
	//			ColumnCenters.push_back((moment.m10 / moment.m00));
	//		}
	//		else {
	//		    cv:Rect rect = boundingRect(Contours[i]);
	//			Centers.push_back(cv::Point2d((rect.x + double(rect.width / 2), rect.y + double(rect.height / 2))));
	//			RowCenters.push_back(rect.y + double(rect.height / 2));
	//			ColumnCenters.push_back(rect.x + double(rect.width / 2));
	//		}
	//		continue;
	//	}
	//	//[2]
	//	//判断当前轮廓是斑点还是孔洞
	//	if (ConnectivityLabels[i] == 1) {
	//		//斑点：
	//		//绘制外层斑点
	//		cv::Rect rect = boundingRect(Contours[i]);
	//		cv::Mat matTemp = cv::Mat::zeros(rect.size(), CV_8UC1);
	//		drawContours(matTemp, Contours, i, 255, FILLED, 8, noArray(), INT_MAX, cv::Point(-rect.x, -rect.y));
	//		//绘制内层孔洞
	//		if (BlobsRelation.count(i) == 1) {
	//			vector<int> holeindex = BlobsRelation.find(i)->second;
	//			vector<vector<cv::Point>> contourstemp;
	//			for (int j = 0; j < holeindex.size(); j++) {
	//				if (holeindex[j]< Contours.size() && Contours[holeindex[j]].size()>1) {
	//					contourstemp.push_back(Contours[holeindex[j]]);
	//				}
	//			}
	//			drawContours(matTemp, contourstemp, -1, 0, FILLED, 8, noArray(), INT_MAX, cv::Point(-rect.x, -rect.y));
	//		}
	//		//
	//		cv::Moments moment = cv::moments(matTemp);
	//		Centers.push_back(cv::Point2d((moment.m10 / moment.m00) + rect.x, (moment.m01 / moment.m00) + rect.y));
	//		RowCenters.push_back((moment.m01 / moment.m00) + rect.y);
	//		ColumnCenters.push_back((moment.m10 / moment.m00) + rect.x);
	//	}
	//	else {
	//		//孔洞：
	//		////绘制外层孔洞
	//		//cv::Rect rect = boundingRect(Contours[i]);
	//		//cv::Mat matTemp = cv::Mat::zeros(rect.size(), CV_8UC1);
	//		//drawContours(matTemp, Contours, i, 255, FILLED, 8, noArray(), INT_MAX, cv::Point(-rect.x, -rect.y));
	//		////绘制内层斑点
	//		//vector<int> blobindex = HolesRelation.find(i)->second;
	//		//for (int j = 0; j < blobindex.size(); j++) {
	//		//	drawContours(matTemp, Contours, blobindex[j], 0, FILLED, 8, noArray(), INT_MAX, cv::Point(-rect.x, -rect.y));
	//		//}
	//		////
	//		//cv::Moments moment = cv::moments(matTemp);
	//		//Centers.push_back(cv::Point2d((moment.m10 / moment.m00) + rect.x, (moment.m01 / moment.m00) + rect.y));
	//		cv::Moments moment = cv::moments(Contours[i]);
	//		Centers.push_back(cv::Point2d((moment.m10 / moment.m00), (moment.m01 / moment.m00)));
	//		RowCenters.push_back((moment.m01 / moment.m00));
	//		ColumnCenters.push_back((moment.m10 / moment.m00));
	//		continue;
	//	}
	//	//
	//}
	//return true;



	///////////////////////////////////////////////【2】不考虑当前轮廓的blob属性
	Centers.clear();
	//
	CenterMassXs.clear();
	CenterMassYs.clear();
	//计算各个轮廓的质心
	for (int i = 0; i < Contours.size(); i++) {
		cv::RotatedRect rect_r = minAreaRect(Contours[i]);
		if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
			Centers.push_back(rect_r.center);
			CenterMassXs.push_back(rect_r.center.x);
			CenterMassYs.push_back(rect_r.center.y);
		}
		else {
			cv::Moments moment = cv::moments(Contours[i]);
			if (moment.m00 != 0) {
				Centers.push_back(cv::Point2d((moment.m10 / moment.m00), (moment.m01 / moment.m00)));
				CenterMassXs.push_back((moment.m10 / moment.m00));
				CenterMassYs.push_back((moment.m01 / moment.m00));
			}
			else {
			    cv:Rect rect = boundingRect(Contours[i]);
				Centers.push_back(cv::Point2d(rect.x + double(rect.width / 2), rect.y + double(rect.height / 2)));
				CenterMassXs.push_back(rect.x + double(rect.width / 2));
				CenterMassYs.push_back(rect.y + double(rect.height / 2));
			}
		}
		continue;
	}
	return true;
}




//【属性6】计算周长
bool InsBlob::CountPerimeter() {
	Perimeters.clear();
	//if (Contours.size() != Hierarchy.size()) {
	//	return false;
	//}
	//计算各个轮廓的周长
	for (int i = 0; i < Contours.size(); i++) {
		Perimeters.push_back(arcLength(Contours[i], 0));
	}
	return true;
}




//【属性7】计算最大内接圆
bool InsBlob::CountMaxCircle() {
	MaxCircles.clear();
	InnerRadius.clear();
	InnerRowCenters.clear();
	InnerColumnCenters.clear();
	//if (Contours.size() != Hierarchy.size()) {
	//	return false;
	//}
	//计算各个轮廓的最大外接圆
	for (int i = 0; i < Contours.size(); i++) {
		InsCircle circle = MaxCircleContour(Contours[i]);
		MaxCircles.push_back(circle);
		InnerRadius.push_back(circle.radius);
		InnerRowCenters.push_back(circle.center.y);
		InnerColumnCenters.push_back(circle.center.x);
	}	
	return true;

}



//【属性8】计算最小外接圆
bool InsBlob::CountMinCircle() {
	MinCircles.clear();
	OuterRadius.clear();
	OuterRowCenters.clear();
	OuterColumnCenters.clear();
	//if (Contours.size() != Hierarchy.size()) {
	//	return false;
	//}
	//计算各个轮廓的最大外接圆
	for (int i = 0; i < Contours.size(); i++) {
		Point2f center;
		float radius;
		minEnclosingCircle(Contours[i], center, radius);
		MinCircles.push_back(InsCircle(center, radius));
		OuterRadius.push_back(radius);
		OuterRowCenters.push_back(center.y);
		OuterColumnCenters.push_back(center.x);
	}
	return true;
}





//【属性12】计算圆度（HalconCircularity）
bool InsBlob::CountCircularityRMS() {
	ACircularityRMSs.clear();
	//计算各个轮廓的Circularity
	double area = 0, len = 0, circularity = 0;
	//Area();
	for (int i = 0; i < Contours.size(); i++) {
		area = Areas[i];
		//[2]计算轮廓的质心
		cv::Point2d center;
		cv::Moments moment = cv::moments(Contours[i]);
		if (moment.m00 != 0) {
			center = cv::Point2d((moment.m10 / moment.m00), (moment.m01 / moment.m00));
		}
		else {
		cv:Rect rect = boundingRect(Contours[i]);
			center = cv::Point2d((rect.x + double(rect.width / 2), rect.y + double(rect.height / 2)));
		}
		//[3]计算轮廓上到质心最远的点的距离
		double dist = 0;
		for (int j = 0; j < Contours[i].size(); j++) {
			if (distance_pp(Contours[i][j], center) > dist) {
				dist = distance_pp(Contours[i][j], center);
			}
		}
		//[4]计算圆度
		if (dist>0) {
			ACircularityRMSs.push_back(area / (3.14159265758*dist*dist));
		}
		else {
			ACircularityRMSs.push_back(0);
		}
	}
	return true;
}



bool InsBlob::CountCircularity() {
	ACircularitys.clear();
	//
	CountArea();
	CountPerimeter();
	//
	for (int i = 0; i < Contours.size(); i++) {
		if (this->Areas[i] < 1e-10) {
			ACircularitys.push_back(0.0);
		}
		else {
			ACircularitys.push_back(max(0.0, min(1.0, pow(this->Perimeters[i],2) / (4 * 3.1415926*this->Areas[i]))));
		}
	}
	return true;
}







bool InsBlob::CountInertiaFeatures() {
	this->InertiaXs.clear();
	this->InertiaYs.clear();
	this->InertiaMins.clear();
	this->InertiaMaxs.clear();
	this->Elongations.clear();
	//
	for (int i = 0; i < Contours.size(); i++) {
		//计算图像矩
		cv::Moments mu = cv::moments(Contours[i]);

		//计算二阶中心矩
		double M20 = mu.m20;
		double M02 = mu.m02;
		double M11 = mu.m11;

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
		this->Elongations.push_back(inertiaMax/ inertiaMin);
	}
	return true;
}




bool InsBlob::CountNumChildren() {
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







//【属性13】计算凸度（HalconConvexity）
bool InsBlob::CountConvexity() {
	Convexitys.clear();
	//if (Contours.size() != Hierarchy.size()) {
	//	return false;
	//}
	//计算各个轮廓的Convexity
	//Area();
	double area = 0, areaConv = 0;
	for (int i = 0; i < Contours.size(); i++) {
		area = Areas[i];
		vector<Point> hull;
		convexHull(Contours[i], hull);
		areaConv = ThisContourArea_Blob(hull);
		double conv = area / areaConv;
		if (conv>1) {
			Convexitys.push_back(1);
		}
		else {
			Convexitys.push_back(conv);
		}
	}
	return true;
}






//【private5】计算轮廓的最大内接圆
InsCircle InsBlob::MaxCircleContour(vector<cv::Point> contour) {
	//计算轮廓的最小外接矩形
	Rect rect = boundingRect(contour);
	Mat  dist = Mat::zeros(Size(rect.x + rect.width + 2, rect.y + rect.height + 2), CV_32F);		//定义一个Mat对象，存放原图中每个点到该轮廓的距离，为浮点型数据
	//遍历每个点，计算该点到轮廓距离
	for (int row = rect.y; row < dist.rows; row++) {
		for (int col = rect.x; col < dist.cols; col++) {
			//通过点多边形检测计算获得点到轮廓距离，并存放至dist中
			dist.at<float>(row, col) = pointPolygonTest(contour, Point(col, row), true);
		}
	}
	//计算dist中，最大值和最小值，以及其位置坐标
	double minVal, maxVal;
	Point maxloc, minloc;
	minMaxLoc(dist, &minVal, &maxVal, &minloc, &maxloc);
	return InsCircle(cv::Point2f(maxloc.x, maxloc.y), abs(maxVal));
}




//【private6】计算两点的距离
double InsBlob::distance_pp(cv::Point p1, cv::Point p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}



//【private7】计算单个轮廓的面积
double InsBlob::ThisContourArea_Blob(vector<cv::Point> contour) {
	//判断是不是共线
	cv::RotatedRect rect_r = minAreaRect(contour);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		return max(rect_r.size.height, rect_r.size.width);
	}
	else {
		return  (contour.size() + cv::contourArea(contour));  //(ceil(contour.size() / 2) +cv::contourArea(contour) + 1)
	}

}

double InsBlob::ThisContourArea_Hole(vector<cv::Point> contour) {
	//判断是不是共线
	cv::RotatedRect rect_r = minAreaRect(contour);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		return max(rect_r.size.height, rect_r.size.width);
	}
	else {
		return  cv::contourArea(contour);  //(-ceil(contour.size() / 2) + cv::contourArea(contour))
	}
}



