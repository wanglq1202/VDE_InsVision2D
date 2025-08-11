#include"pch.h"
#include"InsMath.h"


//-pi到pi
 double InsMath::normalizeAngle(double angle) {
	////【1】原始实现
	//// 将角度映射到[0, 2PI)范围内
	//angle = std::fmod(angle + PI, twoPI);
	//// 将角度映射到[-pi, pi)范围内
	//if (angle < Accurateness) {
	//	angle += PI;
	//}
	//else{
	//	angle -= PI;
	//}
	//return angle;


	////【2】c#实现【可认为是稳定版本】
	// while (angle<-PI) {
	//	 angle += twoPI;
	// }
	// while (angle > PI) {
	//	 angle -= twoPI;
	// }
	// return angle;



	 //【3】测试版本
	 double pihigh = 3.141592653589794;
	 double pilow = 3.141592653589792;
	 double twopi = 3.141592653589793 * 2;

	 while (angle < -pihigh) {
		 angle += twopi;
	 }
	 while (angle > pilow) {
		 angle -= twopi;
	 }
	 return angle;
}



 //0到2pi
 double InsMath::normalizeAngle_2PI(double angle) {
	 angle = std::fmod(angle, twoPI);
	 if (angle < Accurateness) {
		 angle += PI * 2;
	 }
	 //
	 return angle;
 }

 //0到pi
 double InsMath::normalizeAngle_0PI(double angle) {
	 double pihigh = 3.141592653589794;
	 double pilow = 3.141592653589792;
	 double twopi = 3.141592653589793 * 2;

	 while (angle < -pihigh) {
		 angle += twopi;
	 }
	 while (angle > pilow) {
		 angle -= twopi;
	 }
	 if (angle<0) {
		 angle += PI;
	 }
	 return angle;
 }





 //-pi/2到pi/2
 double InsMath::normalizeAngle_halfPI(double angle) {
	 angle = normalizeAngle(angle);
	 if (angle > PI / 2) {
		 angle -= PI;
	 }
	 else if (angle < -PI / 2) {
		 angle += PI;
	 }
	 //
	 return angle;
 }





//[12]计算点到直线的垂足坐标
cv::Point2d InsMath::findfoot(InsLine line, cv::Point2d p)
{
	//cv::Point2d pFoot;
	//float k = 0.0;
	//cv::Point2d end = line.getEnd();
	//if (abs(line.start.x - end.x) < 0.0001)
	//{
	//	pFoot.x = line.start.x;
	//	pFoot.y = p.y;
	//}
	//else {
	//	k = (end.y - line.start.y) * 1.0 / (end.x - line.start.x);
	//	float A = k;
	//	float B = -1.0;
	//	float C = line.start.y - k * line.start.x;
	//	pFoot.x = (B * B * p.x - A * B * p.y - A * C) / (A * A + B * B);
	//	pFoot.y = (A * A * p.y - A * B * p.x - B * C) / (A * A + B * B);
	//}
	//return pFoot;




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
		float A2 = k * k;
		//
		pFoot.x = (p.x + A * p.y - A * C) / (A2 + 1);
		pFoot.y = (A2 * p.y + A * p.x + C) / (A2 + 1);
	}
	return pFoot;
}



bool InsMath::onsegment(cv::Point2d Q, InsLineSegment L)
{
	//【原实现】
	//if (abs((Q.x - L.start.x)*(L.end.y - L.start.y) - (L.end.x - L.start.x)*(Q.y - L.start.y)) < 0.5 &&
	//	min(L.start.x, L.end.x)- Q.x <=1e-10 && 
	//	Q.x - max(L.start.x, L.end.x) <= 1e-10 &&
	//	min(L.start.y, L.end.y) - Q.y <= 1e-10&&
	//	Q.y -max(L.start.y, L.end.y) <= 1e-10) {
	//	return true;
	//}
	//else {
	//	return false;
	//}


	////【新实现】
	//cv::Point2d AP = Q - L.start;
	//cv::Point2d AB = L.end - L.start;
	//double dotProduct = AP.dot(AB);
	//double lengthAB = AB.dot(AB);
	//// 判断条件
	//return (dotProduct >= 0 && dotProduct <= lengthAB);


	//【新实现】
	double temp = abs(this->distancepointpoint(Q, L.start) + this->distancepointpoint(Q, L.end) - this->distancepointpoint(L.end, L.start));
	if (temp<1e-4) {
		return true;
	}
	else {
		return false;
	}

}



double InsMath::distancepointpoint(cv::Point2d start, cv::Point2d end) {
	return sqrt((start.y - end.y)*(start.y - end.y) + (start.x - end.x)*(start.x - end.x));
}



double InsMath::distancepointpoint(double startX, double startY, double endX, double endY) {
	return sqrt((startY - endY)*(startY - endY) + (startX - endX)*(startX - endX));
}





//【2】直线与圆是否相交
bool InsMath::intersectlinecircle(InsLine line, InsCircle circle, vector<cv::Point2d>& pointsintersection) {
	pointsintersection.clear();
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) != 0 &&
		abs((line.start.y - end.y) / (line.start.x - end.x)) < 1e6) {
		//普通斜线
		vector<double> kbArr = binaryEquationGetKB(line.start.x, line.start.y, end.x, end.y);
		double k = kbArr[0];
		double b = kbArr[1];

		double aX = 1 + k * k;
		double bX = 2 * k * (b - circle.center.y) - 2 * circle.center.x;
		double cX = pow(circle.center.x, 2) + pow(b - circle.center.y, 2) - pow(circle.radius, 2);

		pointsintersection.clear();
		vector<double> xArr = quadEquationGetX(aX, bX, cX);
		for (int i = 0; i < xArr.size(); i++) {
			double y = k * xArr[i] + b;
			pointsintersection.emplace_back(xArr[i], y);
		}
		if (pointsintersection.size() > 0) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		//平行于y轴的直线
		if (line.start.x > circle.center.x + circle.radius || line.start.x < circle.center.x - circle.radius) {
			//无交点
			return false;
		}
		else if (line.start.x == circle.center.x + circle.radius || line.start.x == circle.center.x - circle.radius) {
			//一个交点
			pointsintersection.emplace_back(line.start.x, circle.center.y);
			return true;
		}
		else {
			//两个交点
			double d = sqrt(pow(circle.radius,2) - pow(line.start.x - circle.center.x,2));
			pointsintersection.emplace_back(line.start.x, circle.center.y - d);
			pointsintersection.emplace_back(line.start.x, circle.center.y + d);
			return true;
		}
	}
	return false;
}





//求二元一次方程的系数
vector<double> InsMath::binaryEquationGetKB(double x1, double y1, double x2, double y2) {
	double k = (y1 - y2) / (x1 - x2);
	double b = (x1 * y2 - x2 * y1) / (x1 - x2);
	return{ k,b };
}


// 一元二次方程求根
vector<double> InsMath::quadEquationGetX(double a, double  b, double  c) {
	vector<double> xArr;
	double result = pow(b, 2) - 4 * a * c;
	if (result > 0) {
		result = sqrt(result);
		xArr.push_back((-b - result) / (2 * a));
		xArr.push_back((-b + result) / (2 * a));
	}
	else if (result == 0) {
		xArr.push_back(-b / (2 * a));
	}
	return xArr;
}






bool InsMath::intersectcirclecircle(InsCircle circle1, InsCircle circle2, vector<cv::Point2d>& pointsintersection) {
	pointsintersection.clear();
	//
	double a1, b1, R1, a2, b2, R2;
	a1 = circle1.center.x;
	b1 = circle1.center.y;
	R1 = circle1.radius;
	a2 = circle2.center.x;
	b2 = circle2.center.y;
	R2 = circle2.radius;
	//
	double R1R1 = R1 * R1;
	double a1a1 = a1 * a1;
	double b1b1 = b1 * b1;
	double b1b2 = b1 * b2;
	//
	double a1a2 = a1 * a2;
	double a2a2 = a2 * a2;
	double b2b2 = b2 * b2;
	double R1R2 = R1 * R2;
	double R2R2 = R2 * R2;
	//
	double subs1 = a1a1 - 2 * a1a2 + a2a2 + b1b1 - 2 * b1b2 + b2b2;
	double subs2 = -R1R1 * a1 + R1R1 * a2 + R2R2 * a1 - R2R2 * a2 + a1a1 * a1 - a1a1 * a2 - a1 * a2a2 + a1 * b1b1 - 2 * a1*b1b2 + a1 * b2b2 + a2a2 * a2 + a2 * b1b1 - 2 * a2*b1b2 + a2 * b2b2;
	double subs3 = -R1R1 * b1 + R1R1 * b2 + R2R2 * b1 - R2R2 * b2 + a1a1 * b1 + a1a1 * b2 - 2 * a1a2*b1 - 2 * a1a2*b2 + a2a2 * b1 + a2a2 * b2 + b1b1 * b1 - b1b1 * b2 - b1 * b2b2 + b2b2 * b2;
	if ((R1R1 + 2 * R1R2 + R2R2 - a1a1 + 2 * a1a2 - a2a2 - b1b1 + 2 * b1b2 - b2b2)*(-R1R1 + 2 * R1R2 - R2R2 + subs1) < 0) {
		return false;
	}
	//
	float sigma = sqrt((R1R1 + 2 * R1R2 + R2R2 - a1a1 + 2 * a1a2 - a2a2 - b1b1 + 2 * b1*b2 - b2b2)*(-R1R1 + 2 * R1R2 - R2R2 + subs1));
	//分母不为0
	if (abs(subs1) > 1e-8) {
		pointsintersection.emplace_back((subs2 - sigma * b1 + sigma * b2) / (2 * subs1), (subs3 + sigma * a1 - sigma * a2) / (2 * subs1));
		pointsintersection.emplace_back((subs2 + sigma * b1 - sigma * b2) / (2 * subs1), (subs3 - sigma * a1 + sigma * a2) / (2 * subs1));
		return true;
	}
	return false;
}












double InsMath::distancepointline(double x, double y, InsLine line) {
	//计算点到直线的垂足
	cv::Point2d pointfoot = findfoot(line, cv::Point2d(x, y));
	//计算垂足到point的距离
	return distancepointpoint(pointfoot.x, pointfoot.y, x, y);
}




double InsMath::distancepointsegment(double x, double y, InsLineSegment segment, cv::Point2d& pointonsegment) {
	//计算点到直线的垂足
	cv::Point2d FootPoint = findfoot(InsLine(segment.start, segment.end), cv::Point2d(x,y));
	//判断垂足在不在线段上
	if (onsegment(FootPoint, segment) == 1) {
		//垂足在直线上
		pointonsegment = FootPoint;
		return distancepointpoint(FootPoint.x, FootPoint.y, x, y);
	}
	else {
		//垂足不在直线上
		double dist1 = distancepointpoint(segment.start.x, segment.start.y, x,y);
		double dist2 = distancepointpoint(segment.end.x, segment.end.y, x, y);
		if (dist1 < dist2) {
			pointonsegment = segment.start;
			return dist1;
		}
		else {
			pointonsegment = segment.end;
			return dist2;
		}
	}
}




int InsMath::findMin(vector<double> Nums) {
	if (Nums.size() == 0) {
		return -1;
	}
	//
	int indexMin = 0;
	int NumsMin = Nums[0];
	//
	int Numssize = Nums.size();
	for (int i = 0; i < Numssize; i++) {
		if (Nums[i] < NumsMin) {
			NumsMin = Nums[i];
			indexMin = i;
		}
	}
	return indexMin;
}



//////////////////以下五个函数计算直线与椭圆相交


bool InsMath::fun(InsEllipse& e, double x, double y) {
	double a = e.RadiusL;
	double b = e.RadiusS;
	double angle = e.angle;
	double m = e.Center.x;
	double n = e.Center.y;
	//
	double sinangle = sin(angle);
	double cosangle = cos(angle);
	//
	double t1 = pow((x - m) * cosangle + (y - n) * sinangle, 2);
	double t2 = pow((m - x) * sinangle + (y - n) * cosangle, 2);
	return t1 / (a * a) + t2 / (b * b) < 1;
}



double InsMath::fun_d(InsEllipse& e, double x, double y) {
	double a = e.RadiusL;
	double b = e.RadiusS;
	double angle = e.angle;
	double m = e.Center.x;
	double n = e.Center.y;
	//
	double sinangle = sin(angle);
	double cosangle = cos(angle);
	//
	double t1 = pow((x - m) * cosangle + (y - n) * sinangle, 2);
	double t2 = pow((m - x) * sinangle + (y - n) * cosangle, 2);
	return t1 / (a * a) + t2 / (b * b);
}



cv::Point2d InsMath::solve_edge_points(InsEllipse& e, double &k, double &b, int flag) {
	//初始点
	double x = (e.Center.x / k + e.Center.y - b) / (1 / k + k);
	double y = k * x + b;
	if (fun(e, x, y) != 1) {
		cv::Point2d p;
		p.x = MinDouble;
		p.y = MinDouble;
		return p;
	}
	//
	double step = 5;
	if (!flag) {
		step = -step;
	}
	double minstep = 0.0001;
	while (abs(step) > minstep) {
		while (fun(e, x + step, k * (x + step) + b)) {
			x = x + step;
		}
		step = step / 2;
	}
	cv::Point2d p;
	p.x = x;
	p.y = k * x + b;

	return p;
}



vector<cv::Point2d> InsMath::ellipsey(InsEllipse& e, double x) {
	double a = e.RadiusL;
	double b = e.RadiusS;
	double angle = e.angle;
	double m = e.Center.x;
	double n = e.Center.y;
	//
	double sinangle = sin(angle);
	double cosangle = cos(angle);
	//
	double A = cosangle * (x - m);
	double B = sinangle * (m - x);
	//
	double A1 = pow(sinangle, 2) / (a*a) + pow(cosangle, 2) / (b*b);
	double B1 = (2 * A*sinangle) / (a*a) + (2 * B*cosangle) / (b*b);
	double C1 = (A*A) / (a*a) + (B*B) / (b*b) - 1;
	//
	vector<cv::Point2d> points;
	vector<double> ys = quadEquationGetX(A1, B1, C1);
	for (int i = 0; i < ys.size(); i++) {
		points.emplace_back(x, ys[i] + n);
	}
	return points;
}



bool InsMath::get_points_on_line(cv::Point start, cv::Point end, OUT vector<cv::Point> &points) {
	//
	points.clear();
	//
	int startx = start.x;
	int endx = end.x;
	int starty = start.y;
	int endy = end.y;
	//【1】平行于x轴
	if (abs(startx - endx) < 1) {
		if (starty < endy) {
			for (double i = starty; i <= endy; i++) {
				points.emplace_back(start.x, i);
			}
		}
		else {
			for (double i = starty; i >= endy; i--) {
				points.emplace_back(start.x, i);
			}
		}
	}
	//【2】平行于y轴
	else if (abs(starty - endy) < 1) {
		if (startx < endx) {
			for (double i = startx; i <= endx; i++) {
				points.emplace_back(i, starty);
			}
		}
		else {
			for (double i = startx; i >= endx; i--) {
				points.emplace_back(i, starty);
			}
		}
	}
	//【3】斜线
	else {
		double k = double(starty - endy) / double(startx - endx);
		double precision = (abs(double(1) / double(k)) < 1) ? abs(double(1) / double(k)) : 1;
		if (startx < endx) {
			for (double i = startx; i <= endx; i = i + precision) {
				points.emplace_back(i, starty + k * (i - startx));
			}
		}
		else {
			for (double i = startx; i >= endx; i = i - precision) {
				points.emplace_back(i, starty + k * (i - startx));
			}
		}
	}
	return true;
}


//////////////////以下函数计算直线与椭圆的距离
double InsMath::countK(cv::Point2d p1, cv::Point2d p2) {
	double Angle = AnglePointPoint(p1.x, p1.y, p2.x, p2.y);
	return tan(Angle);   // * Pai / 180
}




// 计算椭圆外部一点到椭圆上某个角度点的距离
double InsMath::TangentPoint(InsEllipse mellipse, double rot, double x1, double y1)
{
	double Rx = mellipse.RadiusL;
	double Ry = mellipse.RadiusS;
	double dix = Rx * cos(rot) - x1;
	double diy = Ry * sin(rot) - y1;
	return sqrt(pow(diy, 2) + pow(dix, 2));
}






void InsMath::MapPoint(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation) {
	double sinRotation = sin(Rotation);
	double cosRotation = cos(Rotation);
	//
	newx = x * cosRotation - y * sinRotation + TranslationX;
	newy = x * sinRotation + y * cosRotation + TranslationY;
}

void InsMath::MapPointInvert(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation) {
	double sinRotation = sin(Rotation);
	double cosRotation = cos(Rotation);
	//
	newx = (x - TranslationX) * cosRotation + (y - TranslationY) * sinRotation;
	newy = -(x - TranslationX) * sinRotation + (y - TranslationY)  * cosRotation;
}




double InsMath::distancelinecircle(InsLine line, InsCircle circle, OUT vector<cv::Point2d> &pointsintersection) {
	pointsintersection.clear();
	//
	double xtemp, ytemp;
	double dist = DistancePointLine(circle.center.x, circle.center.y, line, xtemp, ytemp);
	if (dist - circle.radius < -0.000001) {
		//[1]相交
		return MinDouble;
	}
	else if (abs(dist - circle.radius) < 0.000001) {
		//[2]相切，返回切点和距离
		vector<cv::Point2d> interpoints;
		intersectlinecircle(line, circle, interpoints);
		if (interpoints.size() > 0) {
			pointsintersection.push_back(interpoints[0]);
			pointsintersection.push_back(interpoints[0]);
		}
		return 0.0;
	}
	else {
		//[3]相离
		//计算center点在line的垂足
		cv::Point2d pFoot = findfoot(line, circle.center);
		//计算垂足和center线段与圆的交点
		int numpoints_t;
		double x0_t, y0_t, x1_t, y1_t;
		int flag = IntersectSegmentCircle(InsLineSegment(circle.center, pFoot), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
		if (flag!=0 && numpoints_t > 0) {
			pointsintersection.push_back(pFoot);
			pointsintersection.emplace_back(x0_t, y0_t);
		}
		//
		return dist - circle.radius;
	}
}





bool isPointInPolygon(const cv::Point2f& point, const std::vector<cv::Point2f>& polygon) {
	InsMath insmathobj;
	int n = polygon.size();
	int intersectCount = 0;
	//
	float pointy = point.y;
	//
	for (int i = 0; i < n - 1; ++i) {
		cv::Point2f p1 = polygon[i];
		cv::Point2f p2 = polygon[i + 1];

		// 检查射线与多边形的边是否相交
		if ((p1.y <= pointy && p2.y > pointy) || (p1.y > pointy && p2.y <= pointy)) {
			int numPoints;
			double x, y;
			insmathobj.IntersectSegmentLine(InsLineSegment(p1, p2), InsLine(point, 0), numPoints, x, y);


			// 检查交点是否在射线右侧
			if (numPoints > 0 && x > point.x) {
				intersectCount++;
			}
		}
	}
	// 如果交点个数为奇数，点在多边形内部
	return (intersectCount % 2 == 1);
}








int InsMath::IfInPolygon(InsPolygon polygon, cv::Point2d point) {
	//[1]
	if (polygon.points.size()==0) {
		return false;
	}
	//[2]
	if (polygon.points.size() == 1) {
		if (distancepointpoint(polygon.points[0], point)<Accurateness) {
			return true;
		}
		else {
			return false;
		}
	}
	//[3]判断polygon是否共线或者共点
	int n = polygon.points.size();
	int intersectCount = 0;
	for (int i = 0; i < n - 1; ++i) {
		cv::Point2f p1 = polygon.points[i];
		cv::Point2f p2 = polygon.points[i + 1];

		// 检查射线与多边形的边是否相交
		if ((p1.y <= point.y && p2.y > point.y) || (p1.y > point.y && p2.y <= point.y)) {
			int numPoints;
			double x, y;
			this->IntersectSegmentLine(InsLineSegment(p1, p2), InsLine(point, 0), numPoints, x, y);

			// 检查交点是否在射线右侧
			if (numPoints > 0 && x > point.x) {
				intersectCount++;
			}
		}
	}
	// 如果交点个数为奇数，点在多边形内部
	return (intersectCount % 2 == 1);
	
}





//vector<int> InsMath::IfInPolygon(InsPolygon polygon, vector <cv::Point2d> point) {
//	vector<int> flags_r(point.size(), 0);
//	vector<int> flags_b(point.size(), 0);
//	//[1]
//	if (polygon.points.size() == 0) {
//		return flags_r;
//	}
//	//[2]
//	if (polygon.points.size() == 1) {
//		for (int i = 0; i < point.size();i++) {
//			if (distancepointpoint(polygon.points[0], point[i]) < Accurateness) {
//				flags_r[i] = 1;
//			}
//		}
//	}
//	//[3]判断polygon是否共线或者共点
//	int n = polygon.points.size();
//	int intersectCount = 0;
//	for (int i = 0; i < n - 1; ++i) {
//		Point2f p1 = polygon.points[i];
//		Point2f p2 = polygon.points[i + 1];
//		InsLineSegment side(p1, p2);
//		for (int j = 0; j < point.size();j++) {
//			if ((p1.y <= point[j].y && p2.y+1.0 > point[j].y) || (p1.y + 1.0 > point[j].y && p2.y <= point[j].y)) {
//				int numPoints;
//				double x, y;
//				this->IntersectSegmentLine(side, InsLine(point[j], 0), numPoints, x, y);
//				// 检查交点是否在射线右侧
//				if (numPoints > 0 && x > point[j].x) {
//					flags_r[j]++;
//				}
//			}
//			if ((p1.x <= point[j].x && p2.x + 1.0 > point[j].x) || (p1.x + 1.0 > point[j].x && p2.x <= point[j].x)) {
//				int numPoints;
//				double x, y;
//				this->IntersectSegmentLine(side, InsLine(point[j], PI/2), numPoints, x, y);
//				// 检查交点是否在射线右侧
//				if (numPoints > 0 && y > point[j].y) {
//					flags_b[j]++;
//				}
//			}
//		}
//	}
//	// 如果交点个数为奇数，点在多边形内部
//	for (int i = 0; i < flags_r.size();i++) {
//		flags_r[i] = (flags_r[i] % 2 == 1)|| (flags_b[i] % 2 == 1);
//	}
//	//
//	return flags_r;
//}





vector<int> InsMath::IfInPolygon(InsPolygon polygon, vector <cv::Point2d> point) {
	vector<int> flags_r(point.size(), 0);
	vector<int> flags_b(point.size(), 0);
	//[1]
	if (polygon.points.size() == 0) {
		return flags_r;
	}
	//[2]
	if (polygon.points.size() == 1) {
		for (int i = 0; i < point.size(); i++) {
			if (distancepointpoint(polygon.points[0], point[i]) < Accurateness) {
				flags_r[i] = 1;
			}
		}
	}
	//[3]判断polygon是否共线或者共点
	int n = polygon.points.size();
	vector<InsLineSegment> Sides;
	for (int i = 0; i < n - 1; ++i) {
		Sides.push_back(InsLineSegment(polygon.points[i], polygon.points[i+1]));
	}
	cv::Point2d p1, p2;
	int numPoints;
	double x, y;
	InsLine line_x,line_y;
	for (int j = 0; j < point.size(); j++) {
		line_x = InsLine(point[j], 0);
		for (int i = 0; i < n - 1; ++i) {
			p1 = Sides[i].start;
			p2 = Sides[i].end;
			if ((p1.y <= point[j].y && p2.y + 1.0 > point[j].y) || (p1.y + 1.0 > point[j].y && p2.y <= point[j].y)) {
				this->IntersectSegmentLine(Sides[i], line_x, numPoints, x, y);
				// 检查交点是否在射线右侧
				if (numPoints > 0 && x > point[j].x) {
					flags_r[j]++;
				}
			}
		}
		if (flags_r[j] % 2 == 1) {
			flags_r[j] = 1;
			continue;
		}
		//
		line_y = InsLine(point[j], PI / 2);
		for (int i = 0; i < n - 1; ++i) {
			p1 = Sides[i].start;
			p2 = Sides[i].end;
			if ((p1.x <= point[j].x && p2.x + 1.0 > point[j].x) || (p1.x + 1.0 > point[j].x && p2.x <= point[j].x)) {
				this->IntersectSegmentLine(Sides[i], line_y, numPoints, x, y);
				// 检查交点是否在射线右侧
				if (numPoints > 0 && y > point[j].y) {
					flags_b[j]++;
				}
			}
		}
		if (flags_b[j] % 2 == 1) {
			flags_r[j] = 1;
			continue;
		}else{
			flags_r[j] = 0;
		}
	}
	//
	return flags_r;
}






//vector<int> InsMath::IfInPolygon_ROI(InsPolygon polygon, vector <cv::Point> point,int offsetx,int offsety) {
//	vector<int> flags_r(point.size(), 0);
//	vector<int> flags_b(point.size(), 0);
//	//[1]
//	if (polygon.points.size() == 0) {
//		return flags_r;
//	}
//	//[2]
//	if (polygon.points.size() == 1) {
//		for (int i = 0; i < point.size(); i++) {
//			if (distancepointpoint(polygon.points[0].x, polygon.points[0].y, point[i].x + offsetx +0.5, point[i].y + offsety+ 0.5) < Accurateness) {
//				flags_r[i] = 1;
//			}
//		}
//	}
//	//[3]判断polygon是否共线或者共点
//	int n = polygon.points.size();
//	vector<InsLineSegment> Sides;
//	for (int i = 0; i < n - 1; ++i) {
//		Sides.push_back(InsLineSegment(polygon.points[i], polygon.points[i + 1]));
//	}
//	cv::Point2d p1, p2;
//	double pointx,pointy;
//	//
//	int numPoints;
//	double x, y;
//	InsLine line_x, line_y;
//	for (int j = 0; j < point.size(); j++) {
//		pointx = point[j].x+offsetx + 0.5;
//		pointy = point[j].y + offsety + 0.5;		//
//		line_x = InsLine(pointx, pointy, 0);
//		for (int i = 0; i < n - 1; ++i) {
//			p1 = Sides[i].start;
//			p2 = Sides[i].end;
//			if ((p1.y <= pointy && p2.y + 1.0 > pointy) || (p1.y + 1.0 > pointy && p2.y <= pointy)) {
//				this->IntersectSegmentLine(Sides[i], line_x, numPoints, x, y);
//				// 检查交点是否在射线右侧
//				if (numPoints > 0 && x > pointx) {
//					flags_r[j]++;
//				}
//			}
//		}
//		if (flags_r[j] % 2 == 1) {
//			flags_r[j] = 1;
//			continue;
//		}
//		//
//		line_y = InsLine(pointx, pointy, PI / 2);
//		for (int i = 0; i < n - 1; ++i) {
//			p1 = Sides[i].start;
//			p2 = Sides[i].end;
//			if ((p1.x <= pointx && p2.x + 1.0 > pointx) || (p1.x + 1.0 > pointx && p2.x <= pointx)) {
//				this->IntersectSegmentLine(Sides[i], line_y, numPoints, x, y);
//				// 检查交点是否在射线右侧
//				if (numPoints > 0 && y > pointy) {
//					flags_b[j]++;
//				}
//			}
//		}
//		if (flags_b[j] % 2 == 1) {
//			flags_r[j] = 1;
//			continue;
//		}
//		else {
//			flags_r[j] = 0;
//		}
//	}
//	//
//	return flags_r;
//}
//



//vector<int> InsMath::IfInPolygon_ROI(InsPolygon polygon, const vector <cv::Point>& point, int offsetx, int offsety,int rangewidth,int rangeheight) {
//	vector<int> flags_r(point.size(), 0);
//	vector<int> flags_b(point.size(), 0);
//	//[1]
//	if (polygon.points.size() == 0) {
//		return flags_r;
//	}
//	//[2]
//	if (polygon.points.size() == 1) {
//		for (int i = 0; i < point.size(); i++) {
//			if (distancepointpoint(polygon.points[0].x, polygon.points[0].y, point[i].x + offsetx + 0.5, point[i].y + offsety + 0.5) < Accurateness) {
//				flags_r[i] = 1;
//			}
//		}
//	}
//	//[3]判断polygon是否共线或者共点
//	cv::Point2d p1, p2;
//	//
//	int n = polygon.points.size();
//	vector<InsLineSegment> Sides;
//	vector<double> ks, bs;
//	for (int i = 0; i < n - 1; ++i) {
//		p1 = polygon.points[i];
//		p2 = polygon.points[i + 1];
//		Sides.push_back(InsLineSegment(p1, p2));
//		if (abs(p1.x-p2.x)<Accurateness) {
//			ks.push_back(0);
//			bs.push_back(0);
//		}
//		else {
//			double k = (p2.y - p1.y) / (p2.x - p1.x);
//			double b = p1.y - k * p1.x;
//			ks.push_back(k);
//			bs.push_back(b);
//		}
//		
//	}
//	
//	double pointx, pointy;
//	//
//	int numPoints;
//	double x, y;
//	//InsLine line_x, line_y;
//	for (int j = 0; j < point.size(); j++) {
//		//越界判断
//		if (point[j].x  < 0 ||
//			point[j].x  >= rangewidth ||
//			point[j].y  < 0 ||
//			point[j].y >= rangeheight) {
//			flags_r[j] = 1;   //不做后处理的意思
//			continue;
//		}
//		//
//		pointx = point[j].x + offsetx + 0.5;
//		pointy = point[j].y + offsety + 0.5;		//
//		//line_x = InsLine(pointx, pointy, 0);
//		for (int i = 0; i < n - 1; ++i) {
//			p1 = Sides[i].start;
//			p2 = Sides[i].end;
//			if ((pointy <= p1.y  && pointy >= p2.y) || (pointy >= p1.y  && pointy <= p2.y)) {
//				if (abs(Sides[i].start.y- Sides[i].end.y)< Accurateness) {
//					//当前线段与射线平行（水平）
//				}
//				else {
//					//计算y==pointy时直线p1p2上点的x坐标
//					if (abs((p2.x - p1.x)) < Accurateness) {
//						x = p1.x;
//					}
//					else {
//						x = (pointy - bs[i]) / ks[i];
//					}
//					if (x > pointx-1e-10) {
//						flags_r[j]++;
//					}
//				}
//				//this->IntersectSegmentLine(Sides[i], line_x, numPoints, x, y);
//				//// 检查交点是否在射线右侧
//				//if (numPoints > 0 && x > pointx) {
//				//	flags_r[j]++;
//				//}
//			}
//		}
//		if (flags_r[j] % 2 == 1) {
//			flags_r[j] = 1;
//			continue;
//		}
//		//
//		//line_y = InsLine(pointx, pointy, PI / 2);
//		for (int i = 0; i < n - 1; ++i) {
//			p1 = Sides[i].start;
//			p2 = Sides[i].end;
//			if ((pointx <= p1.x  && pointx >= p2.x) || (pointx >= p1.x  && pointx <= p2.x)) {
//				if (abs(Sides[i].start.x - Sides[i].end.x) < Accurateness) {
//					//当前线段与射线平行(竖直)
//				}
//				else {
//					//计算x==pointx时直线p1p2上点的y坐标
//					y = ks[i] * pointx + bs[i];
//					if (y > pointy + 1e-10) {
//						flags_b[j]++;
//					}
//				}
//
//				//this->IntersectSegmentLine(Sides[i], line_y, numPoints, x, y);
//				//// 检查交点是否在射线下侧
//				//if (numPoints > 0 && y > pointy) {
//				//	flags_b[j]++;
//				//}
//			}
//		}
//		if (flags_b[j] % 2 == 1) {
//			flags_r[j] = 1;
//			continue;
//		}
//		else {
//			flags_r[j] = 0;
//		}
//	}
//	//
//	return flags_r;
//}




vector<int> InsMath::IfInPolygon_ROI(InsPolygon polygon, const vector <cv::Point>& point, int offsetx, int offsety, int rangewidth, int rangeheight) {
	vector<int> flags_r(point.size(), 0);
	vector<int> flags_b(point.size(), 0);
	//[1]
	if (polygon.points.size() == 0) {
		return flags_r;
	}
	//[2]
	if (polygon.points.size() == 1) {
		for (int i = 0; i < point.size(); i++) {
			if (distancepointpoint(polygon.points[0].x, polygon.points[0].y, point[i].x + offsetx + 0.5, point[i].y + offsety + 0.5) < Accurateness) {
				flags_r[i] = 1;
			}
		}
	}
	//[3]判断polygon是否共线或者共点
	cv::Point2d p1, p2;
	//
	int n = polygon.points.size();
	vector<InsLineSegment> Sides;
	vector<double> ks, bs;
	for (int i = 0; i < n - 1; ++i) {
		p1 = polygon.points[i];
		p2 = polygon.points[i + 1];
		Sides.push_back(InsLineSegment(p1, p2));
		if (abs(p1.x - p2.x) < Accurateness) {
			ks.push_back(0);
			bs.push_back(0);
		}
		else {
			double k = (p2.y - p1.y) / (p2.x - p1.x);
			double b = p1.y - k * p1.x;
			ks.push_back(k);
			bs.push_back(b);
		}

	}

	double pointx, pointy;
	//
	int numPoints;
	double x, y;
	//InsLine line_x, line_y;
	for (int j = 0; j < point.size(); j++) {
		//越界判断
		if (point[j].x < 0 ||
			point[j].x >= rangewidth ||
			point[j].y < 0 ||
			point[j].y >= rangeheight) {
			flags_r[j] = -1;   //不做后处理的意思
			continue;
		}
		//point[j].x==943&&point[j].y==945
		pointx = point[j].x + offsetx + 0.5;
		pointy = point[j].y + offsety + 0.5;		//
		//line_x = InsLine(pointx, pointy, 0);
		for (int i = 0; i < n - 1; ++i) {
			p1 = Sides[i].start;
			p2 = Sides[i].end;
			if ((pointy <= p1.y  && pointy >= p2.y) || (pointy >= p1.y  && pointy <= p2.y)) {
				if (abs(p1.y - p2.y) < Accurateness) {
					//当前线段与射线平行（水平）
					if (abs(p1.y - pointy) < Accurateness) {
						flags_r[j]++;
					}
				}
				else {
					//计算y==pointy时直线p1p2上点的x坐标
					if (abs((p2.x - p1.x)) < Accurateness) {
						x = p1.x;
					}
					else {
						x = (pointy - bs[i]) / ks[i];
					}
					if (x > pointx-Accurateness) {
						flags_r[j]++;
					}
				}
				//this->IntersectSegmentLine(Sides[i], line_x, numPoints, x, y);
				//// 检查交点是否在射线右侧
				//if (numPoints > 0 && x > pointx) {
				//	flags_r[j]++;
				//}
			}
		}
		if (flags_r[j] % 2 == 1) {
			flags_r[j] = 1;
			continue;
		}
		//
		//line_y = InsLine(pointx, pointy, PI / 2);
		for (int i = 0; i < n - 1; ++i) {
			p1 = Sides[i].start;
			p2 = Sides[i].end;
			if ((pointx <= p1.x  && pointx >= p2.x) || (pointx >= p1.x  && pointx <= p2.x)) {
				if (abs(p1.x - p2.x) < Accurateness) {
					//当前线段与射线平行(竖直)
					if (abs(p1.x - pointx)< Accurateness) {
						flags_b[j]++;
					}
				}
				else {
					//计算x==pointx时直线p1p2上点的y坐标
					y = ks[i] * pointx + bs[i];
					if (y > pointy + Accurateness) {
						flags_b[j]++;
					}
				}

				//this->IntersectSegmentLine(Sides[i], line_y, numPoints, x, y);
				//// 检查交点是否在射线下侧
				//if (numPoints > 0 && y > pointy) {
				//	flags_b[j]++;
				//}
			}
		}
		if (flags_b[j] % 2 == 1) {
			flags_r[j] = 1;
			continue;
		}
		else {
			flags_r[j] = 0;
		}
	}
	//
	return flags_r;
}





//计算ROI和boundingbox专用的简化版直线到椭圆距离

int InsMath::intersectlineellipse_ROI(InsLine line, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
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


double InsMath::DistancePointLine_ROI(double x, double y, InsLine line, double& lineX, double& lineY) {
	//计算点到直线的垂足
	cv::Point2d pointfoot = findfoot(line, cv::Point2d(x, y));
	lineX = pointfoot.x;
	lineY = pointfoot.y;
	//计算垂足到point的距离
	return distancepointpoint(pointfoot.x, pointfoot.y, x, y);
}


double InsMath::distancelineellipse_ROI(InsLine line, InsEllipse ellipse, double& ellipseX, double& ellipseY) {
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





static void MapPoints(vector<cv::Point>& inputpoints, vector<cv::Point>& outputpoints, double CenterX, double CenterY, double TranslationX, double TranslationY, double Rotation) {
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



void InsMath::ellipse2Polyzy_rad(cv::Point2d center, cv::Size2d axes, double angle, double arc_start, double arc_end, double delta, std::vector<cv::Point>& pts)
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

