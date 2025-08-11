#include"pch.h"
#include"PrincipalRotatedRect.h"


bool PrincipalRotatedRect::run(ccInsPoint*points, int contourlength, cv::RotatedRect& minarearect) {
	//
	double angle, centerx, centery;
	if (calculate_majorangle(points, contourlength, centerx, centery, angle)) {
		minarearect = orientedBoundingBox(points, contourlength, centerx, centery, angle);
		return true;
	}
	else {
		minarearect = cv::RotatedRect();
		return true;
	}
	
}


cv::RotatedRect PrincipalRotatedRect::orientedBoundingBox(ccInsPoint*points, int n, double centerX, double centerY, double angle) {

	// 将点集绕中心进行旋转
	double* newxs = new double[n];
	double* newys = new double[n];
	for (int i = 0; i < n; i++) {
		double newx, newy;
		rotatePoint(points[i].X, points[i].Y, { centerX, centerY }, -angle, newx, newy);
		newxs[i] = newx;
		newys[i] = newy;

	}

	////testcode
	//cv::Mat imagedisplay = imread("test.bmp", 1);
	//for (const Point& p : rotatedPoints) {
	//	imagedisplay.at<Vec3b>(p)[0] = 0;
	//	imagedisplay.at<Vec3b>(p)[1] = 0;
	//	imagedisplay.at<Vec3b>(p)[2] = 255;
	//}



	// 计算旋转后的点集的最小外接矩形
	double minX = std::numeric_limits<double>::max();
	double minY = std::numeric_limits<double>::max();
	double maxX = std::numeric_limits<double>::min();
	double maxY = std::numeric_limits<double>::min();

	for (int i = 0; i < n; i++) {
		minX = std::min(minX, double(newxs[i]));
		minY = std::min(minY, double(newys[i]));
		maxX = std::max(maxX, double(newxs[i]));
		maxY = std::max(maxY, double(newys[i]));
	}

	// 将最小外接矩形的顶点逆时针旋转回原始坐标系

	cv::Point2d p0 = rotatePoint({ minX, minY }, { centerX, centerY }, angle);
	cv::Point2d p1 = rotatePoint({ maxX, minY }, { centerX, centerY }, angle);
	cv::Point2d p2 = rotatePoint({ maxX, maxY }, { centerX, centerY }, angle);
	cv::Point2d p3 = rotatePoint({ minX, maxY }, { centerX, centerY }, angle);

	//
	cv::Point2d  center = (p0 + p1 + p2 + p3) / 4;
	double width = distance_pp(p0, p1);
	double height = distance_pp(p1, p2);
	//width += 1;
	//height += 1;
	cv::RotatedRect rectprincipal = cv::RotatedRect(center, cv::Size2d(width, height), RAD2DEG(angle));

	if (newxs != nullptr) {
		delete[] newxs;
	}
	if (newys != nullptr) {
		delete[] newys;
	}
	return rectprincipal;
}



bool PrincipalRotatedRect::calculate_majorangle(ccInsPoint* points, int n, double& centerx, double& centery, double& angle) {
	centerx = 0.0;
	centery = 0.0;
	//
	if (n < 1) {
		return false;
	}
	double m00 = 0.0;
	double m11 = 0.0;
	double m20 = 0.0;
	double m02 = 0.0;

	// 计算零阶矩和中心矩
	for (int i = 0; i < n; i++) {
		m00 += 1.0;  // 这里假设每个点的强度为1，可以根据实际情况调整
		m20 += points[i].X * points[i].X;
		m02 += points[i].Y * points[i].Y;
		m11 += points[i].X * points[i].Y;
		//
		centerx += points[i].X;
		centery += points[i].Y;
	}
	//
	centerx /= m00;
	centery /= m00;
	//
	double aa = m20 / m00 - centerx * centerx;
	double bb = m11 / m00 - centerx * centery;
	double cc = m02 / m00 - centery * centery;
	angle = atan2(2 * bb, (aa - cc)) / 2;//此为形状的方向fastAtan2

	return true;
}




double PrincipalRotatedRect::distance_pp(double p1x, double p1y, double p2x, double p2y) {
	return sqrt((p1x - p2x)*(p1x - p2x) + (p1y - p2y)*(p1y - p2y));
}

double  PrincipalRotatedRect::distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}



cv::Point2d PrincipalRotatedRect::rotatePoint(const cv::Point2d& p, const cv::Point2d& center, double angle) {
	double s = std::sin(angle);
	double c = std::cos(angle);
	double newX = center.x + (p.x - center.x) * c - (p.y - center.y) * s;
	double newY = center.y + (p.x - center.x) * s + (p.y - center.y) * c;
	return cv::Point2d(newX, newY);
}


void PrincipalRotatedRect::rotatePoint(double px, double py, const cv::Point2d& center, double angle, double& newX, double& newY) {
	double s = std::sin(angle);
	double c = std::cos(angle);
	newX = center.x + (px - center.x) * c - (py - center.y) * s;
	newY = center.y + (px - center.x) * s + (py - center.y) * c;
	return;
}

