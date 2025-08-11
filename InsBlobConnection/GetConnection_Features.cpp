#include "pch.h"
#include "InsBlobConnection.h"



////////////////////计算中心

//bool InsBlobConnection::countcenters( vector<Region>& connections, vector<cv::Point2d>& Centers) {
//	///////////////////////////////////////////////【2】不考虑当前轮廓的blob属性
//	Centers.clear();
//	double m00, m10, m01;
//	const vector<int>* vi  = nullptr;
//	//计算各个轮廓的质心
//	for (const Region& element : connections) {
//		m00 = 0.0;
//		m10 = 0.0;
//		m01 = 0.0;
//		for (int r = element.rowstart; r <= element.rowend;r++) {
//			vi = &element.col_informations[r - element.rowstart];
//			for (int i = 0; i < vi->size();i+=2) {
//				for (int c = (*vi)[i]; c <= (*vi)[i+1];c++) {
//					m00 += 1.0;            // 每个点的权重为1，等同于点的个数
//					m10 += c;
//					m01 += r;
//				}
//			}
//		}
//		Centers.emplace_back((m10 / m00)+0.5, (m01 / m00)+0.5);
//	}
//	return true;
//}


////////////////////计算正交外接矩形
cv::Rect InsBlobConnection::countimageboundingbox( vector<cv::Point>& contour) {
	if (contour.size()==0) {
		return cv::Rect(0, 0, -1, -1);
	}
	if (contour.size() == 1) {
		return cv::Rect(contour[0].x, contour[0].y, 1, 1);
	}
	int xmin, xmax, ymin, ymax;
	xmin = contour[0].x;
	xmax = xmin;
	ymin = contour[0].y;
	ymax = ymin;
	for (const cv::Point& element : contour) {
		if (element.x < xmin) {
			xmin = element.x;
		}
		if (element.x > xmax) {
			xmax = element.x;
		}
		if (element.y < ymin) {
			ymin = element.y;
		}
		if (element.y > ymax) {
			ymax = element.y;
		}
	}
	return cv::Rect(xmin, ymin, xmax - xmin + 1, ymax - ymin + 1);
}


cv::Rect InsBlobConnection::countimageboundingbox(Region region) {
	if (region.col_informations.size()==0) {
		cv::Rect(-1, -1,0, 0);
	}
	int xmin = INT_MAX;
	int xmax = INT_MIN;
	for (vector<int>& element : region.col_informations) {
		if (element.size()>0) {
			if (element.front() < xmin) {
				xmin = element.front();
			}
			if (element.back() > xmax) {
				xmax = element.back();
			}
		}

	}
	//
	return cv::Rect(xmin, region.rowstart, xmax - xmin + 1, region.rowend - region.rowstart + 1);
}


bool InsBlobConnection::countimageboundingboxes( vector<Region>& connections, vector<cv::Rect>& Rectangle1s) {
	Rectangle1s.clear();
	int xmin, xmax;
	for (int i = 0; i < connections.size(); i++) {
		xmin = connections[i].col_informations[0].front();
		xmax = connections[i].col_informations[0].back();
		for (const vector<int>& element : connections[i].col_informations) {
			if (element.front() < xmin) {
				xmin = element.front();
			}
			if (element.back() > xmax) {
				xmax = element.back();
			}
		}
		//
		Rectangle1s.emplace_back(xmin, connections[i].rowstart, xmax - xmin + 1, connections[i].rowend- connections[i].rowstart+1);
	}
	return true;
}


////////////////////计算仿射外接矩形
//cv::RotatedRect InsBlobConnection::countminareaboundingbox(vector<cv::Point>& contour) {
//	return cv::minAreaRect(contour);
//
//
//
//	vector<Point2d> p;
//	obb.setVertices(contour);
//	obb.calcOBB(p);
//	cv::Point2d  center = (p[0] + p[1] + p[2] + p[3]) / 4;
//	double width = insmathobject.distancepointpoint(p[0], p[1]);
//	double height = insmathobject.distancepointpoint(p[1], p[3]);
//	double angle = insmathobject.AnglePointPoint(p[0].x, p[0].y, p[1].x,p[1].y)*180. / PI;
//	cv::RotatedRect r(center, cv::Size2d(width, height), angle);
//
//	return cv::RotatedRect((p[0] + p[1] + p[2] + p[3]) / 4, cv::Size2d(insmathobject.distancepointpoint(p[0], p[1]), insmathobject.distancepointpoint(p[1], p[2])), insmathobject.AnglePointPoint(p[0].x, p[0].y, p[1].x, p[1].y)*180. / PI);
//}
//
//
//
//bool InsBlobConnection::countminareaboundingboxes( vector<Region>& connections, vector<cv::RotatedRect>& Rectangle2s) {
//	////【1】实现1
//	//Rectangle2s.clear();
//	//cv::Point center;
//	//double angle, width, height;
//	//const vector<int>* vi = nullptr;
//	////
//	//int index = -1;
//	//Eigen::Matrix2d covariance;
//	//vector<Point> p;
//	//vector<cv::Point> allpoints;
//	//for (const Region& element : connections) {
//	//	index++;
//	//	if (element.area < 2) {
//	//		Rectangle2s.push_back(cv::RotatedRect(cv::Point(element.col_informations[0][0],element.rowstart), cv::Size(1, 1), 0));
//	//		continue;
//	//	}
//	//	//
//	//	int j, i, k;
//	//	int count = 0;
//	//	allpoints.resize(element.area);
//	//	for (j = 0; j < element.col_informations.size(); j++) {
//	//		vi = &element.col_informations[j];
//	//		for (k = 0; k < vi->size(); k += 2) {
//	//			for (i = (*vi)[k]; i<=(*vi)[k+1]; i++) {
//	//				allpoints[count].x = i;
//	//				allpoints[count].y = j + element.rowstart;
//	//				count++;
//	//			}
//	//		}
//	//	}
//	//	Rectangle2s.push_back(SmallestRectangle2(allpoints));
//	//}
//	//return true;
//
//
//
//
//	////【2】实现2
//	//Rectangle2s.clear();
//	//cv::Point center;
//	//double angle, width, height;
//	//const vector<int>* vi = nullptr;
//	////
//	//int index = -1;
//	//vector<Point> p;
//	//vector<cv::Point> allpoints;
//	//for (const Region& element : connections) {
//	//	index++;
//	//	if (element.area < 2) {
//	//		Rectangle2s.push_back(cv::RotatedRect(cv::Point(element.col_informations[0][0], element.rowstart), cv::Size(1, 1), 0));
//	//		continue;
//	//	}
//	//	//
//	//	int j, i, k;
//	//	int count = 0;
//	//	allpoints.resize(element.area);
//	//	for (j = 0; j < element.col_informations.size(); j++) {
//	//		vi = &element.col_informations[j];
//	//		for (k = 0; k < vi->size(); k += 2) {
//	//			for (i = (*vi)[k]; i <= (*vi)[k + 1]; i++) {
//	//				allpoints[count].x = i;
//	//				allpoints[count].y = j + element.rowstart;
//	//				count++;
//	//			}
//	//		}
//	//	}
//	//	//
//	//	cv::Rect r = cv::boundingRect(allpoints);
//	//	RotatedRect rect;
//	//	if (1) {  //r.width < 3 || r.height < 3
//	//		vector<Point2d> p;
//	//		obb.setVertices(allpoints);
//	//		obb.calcOBB(p);
//	//		cv::Point2d  center = (p[0] + p[1] + p[2] + p[3]) / 4;
//	//		double width = insmathobject.distancepointpoint(p[0], p[1]);
//	//		double height = insmathobject.distancepointpoint(p[1], p[3]);
//	//		double angle = insmathobject.AnglePointPoint(p[0].x, p[0].y, p[1].x, p[1].y)*180. / PI;
//	//		rect = cv::RotatedRect(center, cv::Size2d(width, height), angle);
//	//	}
//	//	else {
//	//		rect = cv::minAreaRect(allpoints);
//	//	}
//	//	Rectangle2s.push_back(rect);
//	//}
//	//return true;
//}


////////////////////计算最小外接圆

bool InsBlobConnection::countoutercircles( vector<Region>& connections, vector<InsCircle>& Outercircles) {
	Outercircles.clear();
	cv::Point2f center;
	float radius;
	const vector<int>* vi = nullptr;
	//
	Eigen::Matrix2d covariance;
	vector<cv::Point> allpoints;
	for (const Region& element : connections) {
		int j, i, k;
		int count = 0;
		allpoints.resize(element.area);
		for (j = 0; j < element.col_informations.size(); j++) {
			vi = &element.col_informations[j];
			for (k = 0; k < vi->size(); k += 2) {
				for (i = (*vi)[k]; i <= (*vi)[k + 1]; i++) {
					allpoints[count].x = i;
					allpoints[count].y = j + element.rowstart;
					count++;
				}
			}
		}
		minEnclosingCircle(allpoints, center, radius);
		Outercircles.push_back(InsCircle(center, radius));
	}
	return  true;
}



////////////////////计算最大内接圆
InsCircle InsBlobConnection::countmaxcircle( vector<cv::Point>& contour) {
	//计算轮廓的最小外接矩形
	cv::Rect rect = boundingRect(contour);

	//
	cv::Mat  dist = cv::Mat::zeros(cv::Size(rect.x + rect.width + 2, rect.y + rect.height + 2), CV_32F);		//定义一个Mat对象，存放原图中每个点到该轮廓的距离，为浮点型数据
	//遍历每个点，计算该点到轮廓距离
	for (int row = rect.y; row < dist.rows; row++) {
		for (int col = rect.x; col < dist.cols; col++) {
			//通过点多边形检测计算获得点到轮廓距离，并存放至dist中
			dist.at<float>(row, col) = pointPolygonTest(contour, cv::Point(col, row), true);
		}
	}
	//计算dist中，最大值和最小值，以及其位置坐标
	double minVal, maxVal;
	cv::Point maxloc, minloc;
	minMaxLoc(dist, &minVal, &maxVal, &minloc, &maxloc);
	return InsCircle(cv::Point2f(maxloc.x, maxloc.y), abs(maxVal));
}


                                          

bool InsBlobConnection::countinnercircles( vector<Region>& connections, vector<InsCircle>& Innercircles) {

	Innercircles.clear();
	const vector<int>* vi = nullptr;
	//
	vector<cv::Point> allpoints;
	for (const Region& element : connections) {
		int j, i, k;
		int count = 0;
		allpoints.resize(element.area);
		for (j = 0; j < element.col_informations.size(); j++) {
			vi = &element.col_informations[j];
			for (k = 0; k < vi->size(); k += 2) {
				for (i = (*vi)[k]; i <= (*vi)[k + 1]; i++) {
					allpoints[count].x = i;
					allpoints[count].y = j + element.rowstart;
					count++;
				}
			}
		}
		Innercircles.push_back(countmaxcircle(allpoints));
	}
	return  true;
}



////////////////////计算周长

bool InsBlobConnection::countperimeters( vector<Region>& connections, vector<double>& ContLengths) {
	return true;
}


