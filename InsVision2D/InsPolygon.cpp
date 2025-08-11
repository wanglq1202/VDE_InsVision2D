#include"pch.h"
#include"InsPolygon.h"




//[1]正交外接矩形（rectangle1）
cv::Rect InsCorePolygon::CountBoundingBoxVertical(const vector<cv::Point2d>& polygon) {
	return cv::boundingRect(polygon);
}


//[2]旋转外接矩形（rectangle2）
cv::RotatedRect InsCorePolygon::CountBoundingBoxRotate(const vector<cv::Point2d>& polygon) {
	return minAreaRect(polygon);
}



//[3]旋转外接矩形角度
double InsCorePolygon::CountAngle(const vector<cv::Point2d>& polygon) {
	return DEG2RAD(minAreaRect(polygon).angle);
}


//[4]质心
void moments3(const vector<cv::Point2d>& points, double& m00, double& m10, double& m01) {
	m00 = 0.0;
	m10 = 0.0;
	m01 = 0.0;

	for (const cv::Point2d& p : points) {
		m00 += 1.0;            // 每个点的权重为1，等同于点的个数
		m10 += p.x;
		m01 += p.y;
	}
	return;
}


cv::Point2d InsCorePolygon::CountMedian(const vector<cv::Point2d>& polygon) {
	double m00, m10, m01;
	moments3(polygon, m00, m10, m01);
	if (m00 > 0.0001) {
		return cv::Point2d((m10 / m00), (m01 / m00));
	}
	else {
		return cv::Point2d(MIN_DOUBLE, MIN_DOUBLE);
	}
}

//[5]质心X
double InsCorePolygon::CountMedianX(const vector<cv::Point2d>& polygon) {
	double m00, m10, m01;
	moments3(polygon, m00, m10, m01);
	if (m00 > 0.0001) {
		return m10 / m00;
	}
	else {
		return MIN_DOUBLE;
	}
}




//[6]质心Y
double InsCorePolygon::CountMedianY(const vector<cv::Point2d>& polygon) {
	double m00, m10, m01;
	moments3(polygon, m00, m10, m01);
	if (m00 > 0.0001) {
		return m01 / m00;
	}
	else {
		return  MIN_DOUBLE;
	}
}


  
//[7]计算属性为孔的轮廓面积
double InsCorePolygon::CountAreaHole(const vector<cv::Point2d>& polygon) {
	//判断是不是共线
	cv::RotatedRect rect_r = minAreaRect(polygon);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		return max(rect_r.size.height, rect_r.size.width);
	}
	else {
		return  cv::contourArea(polygon);
	}
}




//[8]计算属性为斑点的轮廓面积
double InsCorePolygon::CountAreaBlob(const vector<cv::Point2d>& polygon) {
	//判断是不是共线
	cv::RotatedRect rect_r = minAreaRect(polygon);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		return max(rect_r.size.height, rect_r.size.width);
	}
	else {
		return  (polygon.size() + cv::contourArea(polygon));
	}
}



//[9]圆度1(Perimeter^2 / (4 x PI x Area))
double InsCorePolygon::CountAcircularity(const vector<cv::Point2d>& polygon) {
	double area = CountAreaBlob(polygon);
	double length = CountBoundaryLength(polygon);
	//
	if (area<1e-10) {
		return 0;
	}
	else {
		return max(0.0,min(1.0, (length*length) / (4 *PI*area)));
	}
}



//[10]圆度2
double InsCorePolygon::CountAcircularityRms(const vector<cv::Point2d>& polygon) {
	//[1]计算面积和质心
	double area = CountAreaBlob(polygon);
	cv::Point2d center = CountMedian(polygon);
	//[2]计算轮廓上到质心最远的点的距离
	double dist = 0;
	for (int j = 0; j < polygon.size(); j++) {
		double d_temp = insmath.distancepointpoint(polygon[j], center);
		if ( d_temp > dist) {
			dist = d_temp;
		}
	}
	//[3]计算圆度
	if (dist > 1e-8) {
		return area / (3.14159265758*dist*dist);
	}
	else {
		return 0;
	}
}




//[11]最小外接圆
InsCircle InsCorePolygon::CountOuterCircle(const vector<cv::Point2d>& polygon){
	cv::Point2f center;
	float radius;
	minEnclosingCircle(polygon, center, radius);
	//
	InsCircle circleresult(center.x, center.y, radius);
	return circleresult;
}






//[12]最大内接圆
InsCircle InsCorePolygon::CountInnerCircle(const vector<cv::Point2d>& polygon) {
	//计算轮廓的最小外接矩形
	cv::Rect rect = boundingRect(polygon);
	cv::Mat dist = cv::Mat::zeros(cv::Size(rect.x + rect.width + 2, rect.y + rect.height + 2), CV_32F);		//定义一个Mat对象，存放原图中每个点到该轮廓的距离，为浮点型数据
	//遍历每个点，计算该点到轮廓距离
	for (int row = rect.y; row < dist.rows; row++) {
		for (int col = rect.x; col < dist.cols; col++) {
			//通过点多边形检测计算获得点到轮廓距离，并存放至dist中
			dist.at<float>(row, col) = pointPolygonTest(polygon, cv::Point(col, row), true);
		}
	}
	//计算dist中，最大值和最小值，以及其位置坐标
	double minVal, maxVal;
	cv::Point maxloc, minloc;
	cv::minMaxLoc(dist, &minVal, &maxVal, &minloc, &maxloc);
	return InsCircle(cv::Point2d(maxloc.x, maxloc.y), abs(maxVal));
}







//[13]周长
inline double distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}

double  InsCorePolygon::CountBoundaryLength(const vector<cv::Point2d>& polygon) {
	if (polygon.size()<2) {
		return polygon.size();
	}
	//
	if (distance_pp(polygon.front(), polygon.back())<1.0) {
		return arcLength(polygon, 1);
	}
	else {
		return arcLength(polygon, 0);
	}
}


