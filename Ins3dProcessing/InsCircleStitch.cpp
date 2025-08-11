#include"pch.h"
#include"InsCircleStitch.h"


void CircleStitch3D::setparameters(vector<cv::Mat>& inputimages, vector<cv::Mat>& inputmasks, vector<double>& angles, double resolution_x_, double resolution_z_) {
	this->InputImages.clear();
	this->InputMasks.clear();
	this->Angles.clear();
	//
	this->InputImages = inputimages;

	////测试代码
	//for (int i = 0; i < this->InputImages.size();i++) {
	//	this->InputImages[i] = this->InputImages[0];
	//}



	this->InputMasks = inputmasks;
	this->Angles = angles;
	//
	this->resolution_x = resolution_x_;
	this->resolution_z = resolution_z_;
}




bool CircleStitch3D::CountCenter(vector<cv::Point>& points, double& centerx, double& centery) {
	if (points.size() == 1) {
		return false; // 返回默认值
	}
	double sumX = 0;
	double sumY = 0;
	for (const auto& point : points) {
		sumX += point.x;
		sumY += point.y;
	}
	centerx = sumX / points.size();
	centery = sumY / points.size();
	return true;
}






void CircleStitch3D::CountCircularityRMS(vector<cv::Point>& points,double& circularity) {
	circularity = 0;
	double area = 0, len = 0;
	double centerx, centery;
	CountCenter(points,centerx,centery);
	//
	double dist = 0;
	for (int i = 0; i < points.size(); i++) {
		double dtemp = insmathobject.distancepointpoint(cv::Point(points[i].x, points[i].y), cv::Point(centerx, centery));
		if (dtemp > dist) {
			dist = dtemp;
		}
	}
	//[4]计算圆度
	if (dist > 0) {
		circularity = area / (3.14159265758*dist*dist);
	}
	else {
		circularity = 0;
	}
	return;
}



void rotatePoint(vector<cv::Point2f>& p, const cv::Point2f& center, double angle) {
	// 将角度转换为弧度
	double rad = angle * PI / 180.0;
	double cosrad = cos(rad);
	double sinrad = sin(rad);
	//
	vector<cv::Point2f> pnew(p.size());
	for (int i = 0; i < p.size(); i++) {
		pnew[i].x = (p[i].x - center.x) * cosrad - (p[i].y - center.y) * sinrad + center.x;
		pnew[i].y = (p[i].x - center.x) * sinrad + (p[i].y - center.y) * cosrad + center.y;
	}
	//
	p = pnew;
	return;
}




//bool CircleStitch3D::Run( vector<vector<InsLineSegment>>& profiles) {
//	profiles.clear();
//	//
//	if (this->InputImages.size()!=this->InputMasks.size() || this->InputImages.size() != this->Angles.size()) {
//		return false;
//	}
//	//
//	int count = this->InputImages.size();
//	int width = this->InputImages[0].cols;
//	//
//	vector<vector<Point2f>> points_seg(count);
//	vector<Point2f> centers(count);
//	//
//	vector<Point2f> points;
//	//
//	//cv::Mat display(300, 300, CV_8UC3, Scalar(0, 0, 0));
//	//
//	for (int i = 0; i < count; i++) {
//		double anglestart = this->Angles[i];
//		uchar* datamask = this->InputMasks[i].data;
//		ushort* dataheightmap = this->InputImages[i].ptr<ushort>(0);
//		//[1]
//		int leftindex = 0;
//		int leftvalue;
//		int rightindex = 0;
//		for (int c = 0; c < width - 1; c++) {
//			if (datamask[c + 1] - datamask[c] > 0) {
//				leftindex = c + 1;
//				leftvalue = dataheightmap[leftindex];
//				break;
//			}
//		}
//		for (int c = width - 1; c >= 0; c--) {
//			if (datamask[c - 1] - datamask[c] > 0) {
//				rightindex = c - 1;
//				break;
//			}
//		}
//		//[2]
//		int topvalue = 65535;
//		int topindex;
//		for (int c = leftindex; c <= rightindex; c++) {
//			if (datamask[c] != 0) {
//				if (dataheightmap[c] < topvalue) {
//					topvalue = dataheightmap[c];
//					topindex = c;
//				}
//			}
//		}
//		//[3]
//		for (int c = leftindex; c <= rightindex; c++) {
//			if (datamask[c] != 0) {
//				points_seg[i].emplace_back(c*resolution_x, dataheightmap[c] * resolution_z);
//			}
//		}
//		//[4]
//		centers[i].x = topindex * resolution_x;
//		double a = (topindex - leftindex)*resolution_x;
//		double b = (leftvalue - topvalue) * resolution_z;
//		centers[i].x = topindex * resolution_x;
//		centers[i].y = topvalue * resolution_z + (a*a + b * b) / (2 * b);
//		//[5]
//		rotatePoint(points_seg[i], centers[i], anglestart);
//		//[6]
//		points.insert(points.end(), points_seg[i].begin(), points_seg[i].end());
//	}
//	//
//	cv::Rect bounding = boundingRect(points);
//	for (int i = 0; i < count; i++) {
//		for (Point2f& p: points_seg[i]) {
//			p -= cv::Point2f(bounding.x, bounding.y);
//		}
//	}
//	////testcode
//	//cv::Mat display(3000,3000,CV_8UC3,Scalar(0,0,0));
//	//for (int i = 0; i < points_seg.size();i++) {
//	//	for (int j = 0; j < points_seg[i].size(); j++) {
//	//		DrawCross(display, points_seg[i][j],90,5,Scalar(0,0,255));
//	//	}
//	//}
//	
//	profiles.resize(points_seg.size());
//	for (int i = 0; i < count; i++) {
//		if (points_seg[i].size()<2) {
//			continue;
//		}
//		else {
//			for (int j = 0; j < points_seg[i].size() - 1; j++) {
//				profiles[i].push_back(InsLineSegment(points_seg[i][j], points_seg[i][j + 1]));
//			}
//		}
//	}
//	//
//	return true;
//}




bool CircleStitch3D::Run(vector<vector<InsLineSegment>>& profiles) {
	profiles.clear();
	//
	if (this->InputImages.size() != this->InputMasks.size() || this->InputImages.size() != this->Angles.size()) {
		return false;
	}
	//
	int count = this->InputImages.size();
	int width = this->InputImages[0].cols;
	//
	vector<vector<cv::Point2f>> points_seg(count);
	vector<cv::Point2f> centers(count);
	vector<cv::Point2f> points;
	//
	for (int i = 0; i < count; i++) {
		uchar* datamask = this->InputMasks[i].data;
		ushort* dataheightmap = this->InputImages[i].ptr<ushort>(0);
		//[1]
		int leftindex = 0;
		int leftvalue;
		int rightindex = 0;
		for (int c = 0; c < width - 1; c++) {
			if (datamask[c + 1] - datamask[c] > 0) {
				leftindex = c + 1;
				leftvalue = dataheightmap[leftindex];
				break;
			}
		}
		for (int c = width - 1; c >= 0; c--) {
			if (datamask[c - 1] - datamask[c] > 0) {
				rightindex = c - 1;
				break;
			}
		}
		//[2]
		int topvalue = 65535;
		vector<int> topindexs;
		for (int c = leftindex; c <= rightindex; c++) {
			if (datamask[c] != 0) {
				if (dataheightmap[c] < topvalue) {
					topvalue = dataheightmap[c];
					topindexs = { c };
				}
				else if (dataheightmap[c] == topvalue) {
					topindexs.push_back(c);
				}
			}
		}
		//
		float topindex;
		if (topindexs.size() % 2 == 1) {
			topindex = topindexs[topindexs.size() / 2] + 0.5;
		}
		else {
			topindex = topindexs[topindexs.size() / 2];
		}
		
		//[3]
		for (int c = leftindex; c <= rightindex; c++) {
			if (datamask[c] != 0) {
				points_seg[i].emplace_back(c*resolution_x, dataheightmap[c] * resolution_z);
			}
		}
		//[4]
		centers[i].x = topindex * resolution_x;
		double a = (topindex - leftindex)*resolution_x;
		double b = (leftvalue - topvalue) * resolution_z;
		centers[i].x = topindex * resolution_x;
		centers[i].y = topvalue * resolution_z + (a*a + b * b) / (2 * b);
	}
	//
	cv::Point2f center(0,0);
	for (int i = 0; i < count; i++) {
		center += centers[i];
	}
	center.x /= count;
	center.y /= count;
	for (int i = 0; i < count; i++) {
		rotatePoint(points_seg[i], center, this->Angles[i]);
		points.insert(points.end(), points_seg[i].begin(), points_seg[i].end());
	}
	//
	cv::Rect bounding = cv::boundingRect(points);
	for (int i = 0; i < count; i++) {
		for (cv::Point2f& p : points_seg[i]) {
			p -= cv::Point2f(bounding.x, bounding.y);
		}
	}
	////testcode
	//cv::Mat display(3000,3000,CV_8UC3,Scalar(0,0,0));
	//for (int i = 0; i < points_seg.size();i++) {
	//	for (int j = 0; j < points_seg[i].size(); j++) {
	//		DrawCross(display, points_seg[i][j],90,5,Scalar(0,0,255));
	//	}
	//}

	profiles.resize(points_seg.size());
	for (int i = 0; i < count; i++) {
		if (points_seg[i].size() < 2) {
			continue;
		}
		else {
			for (int j = 0; j < points_seg[i].size() - 1; j++) {
				profiles[i].push_back(InsLineSegment(points_seg[i][j], points_seg[i][j + 1]));
			}
		}
	}
	//
	return true;
}