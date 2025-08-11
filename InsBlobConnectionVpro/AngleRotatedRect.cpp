#include"pch.h"
#include"AngleRotatedRect.h"

bool AngleRotatedRect::run(ccInsPoint* points, int contourlength, double angle, cv::RotatedRect& minarearect) {
	double centerx = 0.0, centery = 0.0;
	if (contourlength>0) {
		for (int i = 0; i < contourlength; i++) {
			centerx += points[i].X;
			centery += points[i].Y;
		}
		centerx /= contourlength;
		centery /= contourlength;
	}
	else {
		return false;
	}
	//
	minarearect = angleBoundingBox(points, contourlength, centerx, centery, angle);
	return true;
}


cv::RotatedRect AngleRotatedRect::angleBoundingBox(ccInsPoint* points, int n, double centerX, double centerY, double angle) {

	// 将点集绕中心进行旋转
	double* newxs = new double[n];
	double* newys = new double[n];
	for (int i = 0; i < n; i++) {
		double newx, newy;
		rotatePoint(points[i].X, points[i].Y, { centerX, centerY }, -angle, newx, newy);
		newxs[i] = newx;
		newys[i] = newy;

	}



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
	cv::RotatedRect rectangle = cv::RotatedRect(center, cv::Size2d(width, height), RAD2DEG(angle));

	if (newxs!=nullptr) {
		delete[] newxs;
	}
	if (newys != nullptr) {
		delete[] newys;
	}

	return rectangle;
}





double AngleRotatedRect::distance_pp(double p1x, double p1y, double p2x, double p2y) {
	return sqrt((p1x - p2x)*(p1x - p2x) + (p1y - p2y)*(p1y - p2y));
}

double  AngleRotatedRect::distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}



cv::Point2d AngleRotatedRect::rotatePoint(const cv::Point2d& p, const cv::Point2d& center, double angle) {
	double s = std::sin(angle);
	double c = std::cos(angle);
	double newX = center.x + (p.x - center.x) * c - (p.y - center.y) * s;
	double newY = center.y + (p.x - center.x) * s + (p.y - center.y) * c;
	return cv::Point2d(newX, newY);
}


void AngleRotatedRect::rotatePoint(double px, double py, const cv::Point2d& center, double angle, double& newX, double& newY) {
	double s = std::sin(angle);
	double c = std::cos(angle);
	newX = center.x + (px - center.x) * c - (py - center.y) * s;
	newY = center.y + (px - center.x) * s + (py - center.y) * c;
	return;
}

