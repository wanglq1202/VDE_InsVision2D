#include"pch.h"
#include"DistanceLineEllipse.h"

//VPro:输出角度范围-PI到PI
static double AnglePointPoint(double startX, double startY, double endX, double endY) {
	double angle = 0;
	if (abs(startX - endX) != 0 && abs((startY - endY) / (startX - endX)) < 1e10) {
		//斜线
		angle = (double)atan2((endY - startY), (endX - startX));
	}
	else {
		//垂直于y轴
		angle = PI / 2;
	}
	return angle;
}



//[12]计算点到直线的垂足坐标
static cv::Point2d findfoot(InsLine line, cv::Point2d p)
{
	cv::Point2d pFoot;
	float k = 0.0;
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) < 0.0001)
	{
		pFoot.x = line.start.x;
		pFoot.y = p.y;
	}
	else {
		k = (end.y - line.start.y) * 1.0 / (end.x - line.start.x);
		float A = k;
		float B = -1.0;
		float C = line.start.y - k * line.start.x;

		pFoot.x = (B * B * p.x - A * B * p.y - A * C) / (A * A + B * B);
		pFoot.y = (A * A * p.y - A * B * p.x - B * C) / (A * A + B * B);
	}
	return pFoot;
}





static double countK(cv::Point2d p1, cv::Point2d p2) {
	double Angle = AnglePointPoint(p1.x, p1.y, p2.x, p2.y);
	return tan(Angle);   // * Pai / 180
}


static double  distancepointpoint(double startX, double startY, double endX, double endY) {
	return sqrt((startY - endY)*(startY - endY) + (startX - endX)*(startX - endX));
}



static void  MapPoint(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation) {
	newx = x * cos(Rotation) - y * sin(Rotation) + TranslationX;
	newy = x * sin(Rotation) + y * cos(Rotation) + TranslationY;
}

static void  MapPointInvert(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation) {
	newx = (x - TranslationX) * cos(Rotation) + (y - TranslationY) * sin(Rotation);
	newy = -(x - TranslationX) * sin(Rotation) + (y - TranslationY)  * cos(Rotation);
}




//VPro:
//1.不相交：false，0，（0,0），（0,0）
//2.切：true,1,切点，（0,0）
//3.相交：true,2,交点1，交点2


static int IntersectLineEllipse(InsLine line, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	numPoints = 0;
	//
	cv::Point2d mpointStart = line.start;
	cv::Point2d mpointEnd = line.getEnd();

	double TranslationX = ellipse.Center.x;
	double TranslationY = ellipse.Center.y;
	double Rotation = ellipse.angle;

	double newEXLine = 0, newEYLine = 0;
	double newEXEllipse = 0, newEYEllipse = 0;

	double newXStart = 0, newYStart = 0;
	double newXEnd = 0, newYEnd = 0;
	MapPointInvert(mpointStart.x, mpointStart.y, newXStart, newYStart, TranslationX, TranslationY, Rotation);
	MapPointInvert(mpointEnd.x, mpointEnd.y, newXEnd, newYEnd, TranslationX, TranslationY, Rotation);
	//
	double h = 0;
	double k = 0;
	double a = ellipse.RadiusL;
	double b = ellipse.RadiusS;
	//
	double m = (newYEnd - newYStart) / (newXEnd - newXStart);
	double c = -m * newXEnd + newYEnd;
	//
	double eps = c - k;
	double delta = c + m * h;
	double D = sqrt(a * a * m * m + b * b - delta * delta - k * k + 2 * delta*k);
	double E = a * a * m * m + b * b;
	if (E > 0 && std::isnan(D) == false) {
		double x0_ = (h*b *b - m * a *a * eps + a * b*D) / E;
		double x1_ = (h*b  *b - m * a *a * eps - a * b*D) / E;
		double y0_ = (b  *b * delta + k * a *a* m *m + a * b*m*D) / E;
		double y1_ = (b *b  * delta + k * a *a* m *m - a * b*m*D) / E;
		//
		MapPoint(x0_, y0_, x0, y0, TranslationX, TranslationY, Rotation);
		MapPoint(x1_, y1_, x1, y1, TranslationX, TranslationY, Rotation);
		//
		if (distancepointpoint(x0, y0, x1, y1) < Accurateness) {
			x1 = 0;
			y1 = 0;
			numPoints = 1;
			return true;
		}
		else {
			numPoints = 2;
			return true;
		}
	}
	else {
		return false;
	}

}




static double DistancePointLine(double x, double y, InsLine line, double& lineX, double& lineY) {
	//计算点到直线的垂足
	cv::Point2d pointfoot = findfoot(line, cv::Point2d(x, y));
	lineX = pointfoot.x;
	lineY = pointfoot.y;
	//计算垂足到point的距离
	return distancepointpoint(pointfoot.x, pointfoot.y, x, y);
}







//VPro:
//1.不相交：直线到椭圆最小距离、直线上最近的点、椭圆上最近的点
//2.切：0，（0,0），（0,0）
//3.相交：0，（0,0），（0,0）
double DistanceLineEllipse_ROI(InsLine line, InsEllipse ellipse,  double& ellipseX, double& ellipseY) {
	double lineX = 0;
	double lineY = 0;
	ellipseX = 0;
	ellipseY = 0;
	//
	int numpoints_e;
	double x0_e, y0_e, x1_e, y1_e;
	int IfIntersection = IntersectLineEllipse(line, ellipse, numpoints_e, x0_e, y0_e, x1_e, y1_e);
	if (IfIntersection != 0) {
		//【1】直线和椭圆相交或相切
		ellipseX = x0_e;
		ellipseY = y0_e;
		return 0;
	}
	else {
		//【3】直线和椭圆不相交
		cv::Point2d mpointStart = line.start;
		cv::Point2d mpointEnd = line.getEnd();
		//
		double TranslationX = ellipse.Center.x;
		double TranslationY = ellipse.Center.y;
		double Rotation = ellipse.angle;
		//
		double newEXLine = 0, newEYLine = 0;
		double newEXEllipse = 0, newEYEllipse = 0;
		//把直线矫正到标准椭圆的坐标系中
		double newXStart = 0, newYStart = 0;
		double newXEnd = 0, newYEnd = 0;
		MapPointInvert(mpointStart.x, mpointStart.y, newXStart, newYStart, TranslationX, TranslationY, Rotation);
		MapPointInvert(mpointEnd.x, mpointEnd.y, newXEnd, newYEnd, TranslationX, TranslationY, Rotation);
		//
		if (abs(newXStart - newXEnd) < Accurateness) {
			//【3-1】直线与y轴平行
			if (newXStart < 0) {
				newEXEllipse = -ellipse.RadiusL;
				newEYEllipse = 0;

				newEXLine = newXStart;
				newEYLine = 0;
			}
			else {
				newEXEllipse = ellipse.RadiusL;
				newEYEllipse = 0;

				newEXLine = newXStart;
				newEYLine = 0;
			}
		}
		else if (abs(newYStart - newYEnd) < 0.001) {
			//【3-2】直线与x轴平行
			if (newYStart < 0) {
				newEXEllipse = 0;
				newEYEllipse = -ellipse.RadiusS;

				newEXLine = 0;
				newEYLine = newYStart;
			}
			else {
				newEXEllipse = 0;
				newEYEllipse = ellipse.RadiusS;

				newEXLine = 0;
				newEYLine = newYStart;
			}
		}
		else {
			//【3-3】普通斜线
			double k = countK(cv::Point2d(newXStart, newYStart), cv::Point2d(newXEnd, newYEnd));
			double a = ellipse.RadiusL;
			double b = ellipse.RadiusS;
			//
			double newEXEllipse1 = -(k*a*a) / (sqrt(k*k*a*a + b * b));
			double newEYEllipse1 = (b*b) / (sqrt(k*k*a*a + b * b));
			double newEXEllipse2 = (k*a*a) / (sqrt(k*k*a*a + b * b));
			double newEYEllipse2 = -(b*b) / (sqrt(k*k*a*a + b * b));
			//取两点中距离直线比较短的点
			double Linex, Liney;
			if (DistancePointLine(newEXEllipse1, newEYEllipse1, InsLine(cv::Point2d(newXStart, newYStart), cv::Point2d(newXEnd, newYEnd)), Linex, Liney)
				< DistancePointLine(newEXEllipse2, newEYEllipse2, InsLine(cv::Point2d(newXStart, newYStart), cv::Point2d(newXEnd, newYEnd)), Linex, Liney)) {
				newEXEllipse = newEXEllipse1;
				newEYEllipse = newEYEllipse1;
			}
			else {
				newEXEllipse = newEXEllipse2;
				newEYEllipse = newEYEllipse2;
			}
			//
			cv::Point2f pFoot = findfoot(InsLine(cv::Point2d(newXStart, newYStart), cv::Point2d(newXEnd, newYEnd)), cv::Point2f(newEXEllipse, newEYEllipse));
			newEXLine = pFoot.x;
			newEYLine = pFoot.y;

		}
		//
		MapPoint(newEXLine, newEYLine, lineX, lineY, TranslationX, TranslationY, Rotation);
		MapPoint(newEXEllipse, newEYEllipse, ellipseX, ellipseY, TranslationX, TranslationY, Rotation);
		return distancepointpoint(lineX, lineY, ellipseX, ellipseY);
	}
}










void MapPoints(vector<cv::Point>& inputpoints, vector<cv::Point>& outputpoints, double CenterX, double CenterY, double TranslationX, double TranslationY, double Rotation) {
	double sinRotation = sin(Rotation);
	double cosRotation = cos(Rotation);
	//
	int inputpointsnum = inputpoints.size();
	outputpoints.resize(inputpointsnum);
	//
	for (int i = 0; i < inputpointsnum; i++) {

		outputpoints[i].x = (inputpoints[i].x - CenterX) * cosRotation - (inputpoints[i].y - CenterY) * sinRotation + TranslationX + CenterX;
		outputpoints[i].y = (inputpoints[i].x - CenterX) * sinRotation + (inputpoints[i].y - CenterY) * cosRotation + TranslationY + CenterY;

	}
}




double AngleLineLine(InsLine lineA, InsLine lineB) {
	double angle = normalizeAngle(lineB.angle - lineA.angle);
	return angle;
}



double normalizeAngle_2PI(double angle) {
	angle = std::fmod(angle, twoPI);
	if (angle < 0) {
		angle += PI * 2;
	}
	//
	return angle;
}




void ellipse2Polyzy_rad(cv::Point2d center, cv::Size2d axes, double angle, double arc_start, double arc_end, double delta, std::vector<cv::Point>& pts)
{
	CV_Assert(0 < delta && delta <= PI);

	float alpha, beta;
	float i;

	while (angle < 0)
		angle += PI * 2;
	while (angle > PI * 2)
		angle -= PI * 2;

	if (arc_start > arc_end)
	{
		i = arc_start;
		arc_start = arc_end;
		arc_end = i;
	}
	while (arc_start < 0)
	{
		arc_start += PI * 2;
		arc_end += PI * 2;
	}
	while (arc_end > PI * 2)
	{
		arc_end -= PI * 2;
		arc_start -= PI * 2;
	}
	if (arc_end - arc_start > PI * 2)
	{
		arc_start = 0;
		arc_end = PI * 2;
	}




	//cv::Mat imagedisp = cv::Mat::zeros(1000, 1000, CV_8UC1);
	//cv::ellipse(imagedisp, center, axes,RAD2DEG(angle), 0, 360, 1, FILLED, LINE_8);
	//DrawLineIns_gray(imagedisp, InsLine(center.x, center. y, angle), 2);
	//DrawLineIns_gray(imagedisp, InsLine(center.x, center.y, 0), 2);
	//DrawLineIns_gray(imagedisp, InsLine(center.x, center.y, -angle), 2);




	//【1】椭圆旋转为0度椭圆
	double angleoffset = -angle;
	//
	vector<cv::Point> pts_;
	for (i = arc_start + angleoffset; i < arc_end + angleoffset + delta; i += delta) {
		double pointAngleRadians = normalizeAngle_2PI(i);

		double a = axes.width;
		double b = axes.height;
		double tana = tan(pointAngleRadians);

		// 计算点的坐标
		cv::Point pt;

		if (abs(pointAngleRadians - PI / 2 * 3) < 0.01) {
			pt.x = 0;
			pt.y = -b;
		}
		else if (abs(pointAngleRadians - PI / 2) < 0.01) {
			pt.x = 0;
			pt.y = b;
		}
		else if (pointAngleRadians < PI / 2) {
			pt.x = a * b / sqrt(b * b + tana * tana * a * a);
			pt.y = b * sqrt(a * a - pt.x * pt.x) / a;
		}
		else if (pointAngleRadians > PI / 2 * 3) {
			pt.x = a * b / sqrt(b * b + tana * tana * a * a);
			pt.y = -b * sqrt(a * a - pt.x * pt.x) / a;
		}
		else if (pointAngleRadians < PI) {
			pt.x = -a * b / sqrt(b * b + tana * tana * a * a);
			pt.y = b * sqrt(a * a - pt.x * pt.x) / a;
		}
		else {
			pt.x = -a * b / sqrt(b * b + tana * tana * a * a);
			pt.y = -b * sqrt(a * a - pt.x * pt.x) / a;
		}



		pt.x += center.x;
		pt.y += center.y;



		//DrawCross(imagedisp, pt, 45, 1, 3);

		pts_.push_back(pt);
	}

	//DrawCrosses(imagedisp, pts, 45, 10, 3, 1);




	//【2】点集旋转
	MapPoints(pts_, pts, center.x, center.y, 0, 0, angle);





	// If there are no points, it's a zero-size polygon
	if (pts.size() == 1) {
		pts.assign(2, center);
	}

	//
	pts.push_back(center);

	//DrawCrosses(imagedisp, pts, 45, 10, 3, 1);
}


