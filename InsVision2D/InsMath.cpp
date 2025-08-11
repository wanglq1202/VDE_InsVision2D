#include"pch.h"
#include"InsMath.h"

InsMath::InsMath() {
	// 构造函数的实现
}

InsMath::~InsMath() {
	// 析构函数的实现
}



//VPro:输出角度范围-PI到PI
double InsMath::AngleLineLine(InsLine lineA, InsLine lineB) {
	double angle = normalizeAngle(lineB.angle - lineA.angle);
	return angle;
}




//VPro:输出角度范围-PI到PI
double InsMath::AnglePointPoint(double startX, double startY, double endX, double endY) {
	double angle = 0;
	if (abs(startX - endX) != 0 &&  abs((startY - endY) / (startX - endX)) < 1e10) {
		//斜线
		angle = normalizeAngle((double)atan2((endY - startY), (endX - startX)));
	}
	else {
		//垂直于y轴
		if (startY> endY) {
			angle = -halfPI;
		}
		else {
			angle = halfPI;
		}
	}
	return angle;
}




//VPro:
//参考点是Point2d(startX, startY), cv::Point2d(endX, endY)的中点
//角度是线段(startX, startY),(endX, endY)的旋转加上PI/2
//【疑问：目前测试下来，-PI / 2时和康耐视结果一样，和帮助文档不太一致】
InsLine InsMath::CreateLineBisectingPointPoint(double startX, double startY, double endX, double endY) {              //string selectedSpaceName
	InsLine line(cv::Point2d(startX, startY), cv::Point2d(endX, endY));
	InsLine linereult(cv::Point2d((startX + endX) / 2, (startY + endY) / 2), line.angle);
	linereult.angle -= PI / 2;
	return linereult;
}




//VPro:
//参考点是Point2d(x, y)
//角度是line.angle
InsLine InsMath::CreateLineParallel(double x, double y, InsLine line) {
	return InsLine(cv::Point2d(x, y), line.angle);
}




//VPro:
//参考点是Point2d(x, y)
//角度是line.angle+PI/2
InsLine InsMath::CreateLinePerpendicular(double x, double y, InsLine line) {
	double angle = line.angle;    // * 180 / 3.1415926
	if (angle < 0) {
		angle = PI + angle;
	}
	return InsLine(cv::Point2d(x, y), angle + PI / 2);
}



//VPro:
//起始点：线段a和线段b起点的中心值
//结束点：线段a和线段b终点的中心值
InsLineSegment InsMath::CreateSegmentByAveragingSegments(InsLineSegment segmentA, InsLineSegment segmentB) {
	InsLineSegment segmentresult;
	double dist1 = distancepointpoint(segmentA.start.x, segmentA.start.y, segmentB.start.x, segmentB.start.y)+
		           distancepointpoint(segmentA.end.x, segmentA.end.y, segmentB.end.x, segmentB.end.y);
	double dist2 = distancepointpoint(segmentA.start.x, segmentA.start.y, segmentB.end.x, segmentB.end.y)+
		           distancepointpoint(segmentA.end.x, segmentA.end.y, segmentB.start.x, segmentB.start.y);
	if (dist1 < dist2) {
		segmentresult.start = (segmentA.start + segmentB.start) / 2;
		segmentresult.end = (segmentA.end + segmentB.end) / 2;
	}
	else {
		segmentresult.start = (segmentA.start + segmentB.end) / 2;
		segmentresult.end = (segmentA.end + segmentB.start) / 2;
	}
	return segmentresult;
}



//VPro:
//1.切：0，（0,0），（0,0）
//2.相交：0，（0,0），（0,0）
//3.重合：0，（0,0），（0,0）
//4.不相交：-圆a到圆b最小距离、圆a上最近的点、圆b上最近的点
//5.同心：-从圆a到圆b的距离、圆a上任意一点、圆b上任意一点
double InsMath::DistanceCircleCircle(InsCircle circleA, InsCircle circleB, double& circleAX, double& circleAY, double& circleBX, double& circleBY) {
	circleAX = 0;
	circleAY = 0;
	circleBX = 0;
	circleBY = 0;
	//
	int numPoints;
	double temp;
	int flag = IntersectCircleCircle(circleA, circleB, numPoints, temp, temp, temp, temp, temp, temp, temp, temp);
	//
	if (flag == 1) {
		//1.两圆相切
		//2.两圆相交
		//3.两圆重合
		return 0;
	}
	else {
		double dist = distancepointpoint(circleA.center, circleB.center);   //中心距离
		double r = circleA.radius + circleB.radius;
		if (dist - r > Accurateness) {
			//4.相离，两个点
			dist = dist - (circleA.radius + circleB.radius);
			int numpoints_t;
			double x0_t,  y0_t,  x1_t,  y1_t;
			this->IntersectSegmentCircle(InsLineSegment(circleA.center, circleB.center), circleA, numpoints_t, x0_t, y0_t, x1_t, y1_t);
			if (numpoints_t> 0) {
				circleAX = x0_t;
				circleAY = y0_t;
			}
			this->IntersectSegmentCircle(InsLineSegment(circleA.center, circleB.center), circleB, numpoints_t, x0_t, y0_t, x1_t, y1_t);
			if (numpoints_t > 0) {
				circleBX = x0_t;
				circleBY = y0_t;
			}
			return dist;
		}
		else {
			//5.互相包含
			if (dist < Accurateness) {
				//【1】同心但不重合
				circleAX = circleA.center.x;
				circleAY = circleA.center.y+ circleA.radius;
				circleBX = circleA.center.x;
				circleBY = circleA.center.y + circleB.radius;
				return -(circleB.radius - circleA.radius);
			}
			else {
				//【2】不共心
				dist = -(circleB.radius - circleA.radius);
				//
				vector<cv::Point2d> interpoints1;
				intersectlinecircle(InsLine(circleA.center, circleB.center), circleA, interpoints1);
				vector<cv::Point2d> interpoints2;
				intersectlinecircle(InsLine(circleA.center, circleB.center), circleB, interpoints2);
				//
				cv::Point2d p1, p2;
				if (distancepointpoint(interpoints1[0].x, interpoints1[0].y, circleB.center.x, circleB.center.y) < distancepointpoint(interpoints1[1].x, interpoints1[1].y, circleB.center.x, circleB.center.y)) {
					p1 = interpoints1[0];
				}
				else {
					p1 = interpoints1[1];

				}
				//
				if (distancepointpoint(p1.x, p1.y, interpoints2[0].x, interpoints2[0].y) < distancepointpoint(p1.x, p1.y, interpoints2[1].x, interpoints2[1].y)) {
					p2 = interpoints2[0];
				}
				else {
					p2 = interpoints2[1];
				}
				circleAX = p1.x;
				circleAY = p1.y;
				circleBX = p2.x;
				circleBY = p2.y;
			}
		}
		return dist;

	}
}





//VPro:
//1.不相交：直线到圆最小距离、直线上最近的点、圆上最近的点
//2.切：0，（0,0），（0,0）
//3.相交：0，（0,0），（0,0）
double InsMath::DistanceLineCircle(InsLine line, InsCircle circle, double&  lineX, double&  lineY, double&  circleX, double&  circleY) {
	lineX = 0;
	lineY = 0;
	circleX = 0;
	circleY = 0;
	//
	int numpoints_t;
	double x0_t, y0_t, x1_t, y1_t;
	int flag = this->IntersectLineCircle(line, circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
	if (flag!=0) {
		//[1]相交
		//[2]相切
		return 0;
	}
	else{
		//[3]不相交
		//计算center点在line的垂足
		cv::Point2d pFoot = findfoot(line, circle.center);
		//计算垂足和center线段与圆的交点
		IntersectSegmentCircle(InsLineSegment(circle.center, pFoot), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
		if (numpoints_t > 0) {
			lineX = pFoot.x;
			lineY = pFoot.y;
			circleX = x0_t;
			circleY = y0_t;
		}
		return distancepointpoint(pFoot, cv::Point2d(circleX, circleY));
	}
}





//VPro:
//1.不相交：直线到椭圆最小距离、直线上最近的点、椭圆上最近的点
//2.切：0，（0,0），（0,0）
//3.相交：0，（0,0），（0,0）
double InsMath::DistanceLineEllipse(InsLine line, InsEllipse ellipse, double& lineX, double& lineY, double& ellipseX, double& ellipseY) {
	lineX = 0;
	lineY = 0;
	ellipseX = 0;
	ellipseY = 0;
	//
	int numpoints_e;
	double x0_e, y0_e, x1_e, y1_e;
	int IfIntersection = IntersectLineEllipse(line, ellipse, numpoints_e, x0_e, y0_e, x1_e, y1_e);
	if (IfIntersection != 0) {
		//【1】情况1：直线和椭圆相交
		//【2】情况2：直线和椭圆相切
		return 0;
	}
	else {
		//【3】情况3：直线和椭圆不相交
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
		return distancepointpoint(cv::Point2d(lineX, lineY), cv::Point2d(ellipseX, ellipseY));
	}
}



//VPro:
//1.点在圆内：-（x,y）到圆最短距离、圆上最近点
//2.点在圆心上：圆的半径，圆上任意一点
//3.点在圆上：0，（x,y）
//4.点在圆外：（x,y）到圆最短距离、圆上最近点
double InsMath::DistancePointCircle(double x, double y, InsCircle circle, double& circleX, double& circleY) {
	circleX = 0;
	circleY = 0;
	//判断点与圆的关系
	double dist = distancepointpoint(x,y, circle.center.x, circle.center.y);
	if (dist - circle.radius < Accurateness) {
		//1.点在圆内
		if (dist < Accurateness) {
			//点在圆心上
			circleX = circle.center.x;
			circleY = circle.center.y + circle.radius;
			return -circle.radius;
		}
		else {
			//点不在圆心上
			vector<cv::Point2d> interpoints;
			intersectlinecircle(InsLine(circle.center, cv::Point2d(x, y)), circle, interpoints);
			if (interpoints.size() == 2) {
				if (distancepointpoint(interpoints[0].x, interpoints[0].y, x, y) < distancepointpoint(interpoints[1].x, interpoints[1].y, x, y)) {
					circleX = interpoints[0].x;
					circleY = interpoints[0].y;
				}
				else {
					circleX = interpoints[1].x;
					circleY = interpoints[1].y;
				}
			}
			return -(circle.radius - dist);
		}

	}
	else if (abs(dist - circle.radius) < Accurateness) {
		//2.点在圆上
		circleX = x;
		circleY = y;
		return 0;

	}
	else {
		//3.点在圆外
		int numpoints_t;
		double x0_t, y0_t, x1_t, y1_t;
		IntersectSegmentCircle(InsLineSegment(circle.center, cv::Point2d(x,y)), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
		if (numpoints_t > 0) {
			circleX = x0_t;
			circleY = y0_t;
		}
		return dist - circle.radius;
	}
	return 0;
}




//VPro:
//1.点在椭圆内：-（x,y）到椭圆最短距离、圆上最近点（如果存在等距返回之一）
//2.点在椭圆外：（x,y）到圆最短距离、圆上最近点
//3.点在椭圆上：0，（x,y）
//4.椭圆是圆并且点在圆心上：圆的半径，圆上任意一点
double InsMath::DistancePointEllipse(double x, double y, InsEllipse ellipse, double& ellipseX, double& ellipseY) {
	ellipseX = 0;
	ellipseY = 0;
	//
	double mDistance;
	//
	double TranslationX = ellipse.Center.x;
	double TranslationY = ellipse.Center.y;
	double Rotation = ellipse.angle;   // * Pai / 180.0
	//
	double newX = 0, newY = 0;
	double newEX, newEY;
	MapPointInvert(x, y, newX, newY, TranslationX, TranslationY, Rotation);
	//点在椭圆外部与点在椭圆内部分开处理
	if (this->InsidePointEllipse(x, y, ellipse) == 0) {
		//[1]如果点在椭圆外部
		if (newX == 0) {
			newEX = newX;
			if (newY < 0) {
				newEY = -ellipse.RadiusS;
			}
			else {
				newEY = ellipse.RadiusS;
			}
			mDistance = abs(y - newEY);
		}
		else if (newY == 0) {
			newEY = newY;
			if (newX < 0) {
				newEX = -ellipse.RadiusL;
			}
			else {
				newEX = +ellipse.RadiusL;
			}
			mDistance = abs(x - newEX);
		}
		else {
			double tolerance = 0.0001; // 精度
			double rotStep = 1.0;
			double a = 1.0; // 初始迭代值
			a = atan2(newY, newX);
			//
			double delta = MaxDouble; // 迭代值变化量
			double Rx = ellipse.RadiusL;
			double Ry = ellipse.RadiusS;
			//
			double f = TangentPoint(ellipse, a, newX, newY);
			double smallest = f;
			double aNew = a;
			//
			double x_pre = Rx * cos(a);
			double y_pre = Ry * sin(a);
			double x_last = 0, y_last = 0;


			while (delta > tolerance)
			{
				if (rotStep == 0)
				{
					break;
				}
				double aL = aNew;
				double aR = aNew;

				double fL = MaxDouble;
				double fR = MaxDouble;
				while (abs(fL) >= abs(smallest))
				{

					aL = aL - rotStep;
					fL = TangentPoint(ellipse, aL, newX, newY);

					if (fL < smallest)
					{
						smallest = fL;
						aNew = aL;
						x_last = Rx * cos(aNew);
						y_last = Ry * sin(aNew);
					}
					if (fL >= smallest)
						break;

				}
				while (abs(fR) >= abs(smallest))
				{
					aR = aR + rotStep;
					fR = TangentPoint(ellipse, aR, newX, newY);

					if (fR < smallest)
					{
						smallest = fR;
						aNew = aR;
						x_last = Rx * cos(aNew);
						y_last = Ry * sin(aNew);
					}
					if (fR >= smallest)
						break;
				}


				rotStep = rotStep / 2.0000000000;

				delta = max(rotStep, smallest);
				delta = max(delta, abs(x_last - x_pre));
				delta = max(delta, abs(y_last - y_pre));
				x_pre = x_last;
				y_pre = y_last;


			}

			newEX = ellipse.RadiusL *cos(aNew);
			newEY = ellipse.RadiusS * sin(aNew);
			mDistance = sqrt(pow((newEX - newX), 2) + pow((newEY - newY), 2));
		}

		cv::Point2d pointresult;
		MapPoint(newEX, newEY, pointresult.x, pointresult.y, TranslationX, TranslationY, Rotation);
		ellipseX = pointresult.x;
		ellipseY = pointresult.y;
		return mDistance;
	}
	else {
		//[2]如果点在椭圆内部
		if (newX == 0) {
			newEX = newX;
			if (newY < 0) {
				newEY = -ellipse.RadiusS;
			}
			else {
				newEY = ellipse.RadiusS;
			}
			mDistance = abs(y - newEY);
		}
		else if (newY == 0) {
			newEY = newY;
			if (newX < 0) {
				newEX = -ellipse.RadiusL;
			}
			else {
				newEX = +ellipse.RadiusL;
			}
			mDistance = abs(x - newEX);
		}
		else {
			double tolerance = 0.0001; // 精度
			double rotStep = 1.0;
			double a = 1.0; // 初始迭代值
			a = atan2(newY, newX);
			//
			double delta = MaxDouble; // 迭代值变化量
			double Rx = ellipse.RadiusL;
			double Ry = ellipse.RadiusS;
			//
			double f = TangentPoint(ellipse, a, newX, newY);
			double smallest = f;
			double aNew = a;
			//
			double x_pre = Rx * cos(a);
			double y_pre = Ry * sin(a);
			double x_last = 0, y_last = 0;


			while (delta > tolerance)
			{
				if (rotStep==0)
				{
					break;
				}
				double aL = aNew;
				double aR = aNew;

				double fL = MaxDouble;
				double fR = MaxDouble;
				while (abs(fL) >= abs(smallest))
				{

					aL = aL - rotStep;
					fL = TangentPoint(ellipse, aL, newX, newY);

					if (fL < smallest)
					{
						smallest = fL;
						aNew = aL;
						x_last = Rx * cos(aNew);
						y_last = Ry * sin(aNew);
					}
					if (fL >= smallest)
						break;

				}
				while (abs(fR) >= abs(smallest))
				{
					aR = aR + rotStep;
					fR = TangentPoint(ellipse, aR, newX, newY);

					if (fR < smallest)
					{
						smallest = fR;
						aNew = aR;
						x_last = Rx * cos(aNew);
						y_last = Ry * sin(aNew);
					}
					if (fR >= smallest)
						break;
				}


				rotStep = rotStep / 2.0000000000;

				delta = max(rotStep, smallest);
				delta = max(delta, abs(x_last - x_pre));
				delta = max(delta, abs(y_last - y_pre));
				x_pre = x_last;
				y_pre = y_last;


			}

			newEX = ellipse.RadiusL *cos(aNew);
			newEY = ellipse.RadiusS * sin(aNew);
			mDistance = sqrt(pow((newEX - newX), 2) + pow((newEY - newY), 2));
		}

		cv::Point2d pointresult;
		MapPoint(newEX, newEY, pointresult.x, pointresult.y, TranslationX, TranslationY, Rotation);
		ellipseX = pointresult.x;
		ellipseY = pointresult.y;
		return -mDistance;
	}

}




double InsMath::DistancePointLine(double x, double y, InsLine line, double& lineX, double& lineY) {
	//计算点到直线的垂足
	cv::Point2d pointfoot = findfoot(line, cv::Point2d(x, y));
	lineX = pointfoot.x;
	lineY = pointfoot.y;
	//计算垂足到point的距离
	return distancepointpoint(pointfoot.x, pointfoot.y, x, y);
}





//VPro:输出角度范围-PI到PI
double InsMath::DistancePointPoint(double startX, double startY, double endX, double endY, double& angle) {
	angle = AnglePointPoint( startX,  startY,  endX,  endY);
	return sqrt((startY - endY)*(startY - endY) + (startX - endX)*(startX - endX));
}



//VPro:
//1.点在polygon内部时，距离为负值
//2.当存在多个点距离相同时，随机返回其中一个
double InsMath::DistancePointPolygon(double x, double y, InsPolygon polygon, double& polygonX, double& polygonY) {
	polygonX = 0;
	polygonY = 0;
	//[1]输入polygon为空
	if (polygon.points.size() == 0) {
		return 0;
	}
	//[2]输入polygon只有一个点
	if (polygon.points.size() == 1) {
		polygonX = polygon.points[0].x;
		polygonY = polygon.points[0].y;
		return distancepointpoint(x, y, polygonX, polygonY);
	}
	//[3]输入polygon只有两个点
	if (polygon.points.size() == 2) {
		cv::Point2d ptemp;
		double dist = distancepointsegment(x, y, InsLineSegment(polygon.points[0], polygon.points[1]), ptemp);
		polygonX = ptemp.x;
		polygonY = ptemp.y;
		return dist;
	}
	//[4]输入polygon大于等于三个点
	double distancemin = distancepointpoint(x,y, polygon.points[0].x, polygon.points[0].y) + 1;
	InsLineSegment line;
	for (int i = 0; i < polygon.points.size(); i++) {
		if (i == polygon.points.size() - 1) {
			line.start = polygon.points[i];
			line.end = polygon.points[0];
		}
		else {
			line.start = polygon.points[i];
			line.end = polygon.points[i + 1];
		}
		cv::Point2d pointsnow;
		double distancenow = distancepointsegment(x,y, line, pointsnow);
		if (distancenow < distancemin) {
			distancemin = distancenow;
			//
			polygonX = pointsnow.x;
			polygonY = pointsnow.y;
		}
	}
	if (IfInPolygon(polygon,cv::Point2d(x,y))) {
		//点在polygon内
		return -distancemin;
	}
	else {
		//点在polygon外
		return distancemin;
	}
	

}




double InsMath::DistancePointSegment(double x, double y, InsLineSegment segment, double& segmentX, double& segmentY) {
	cv::Point2f FootPoint = findfoot(InsLine(segment.start,segment.end), cv::Point2d(x,y));
	//判断垂足在不在线段上
	if (onsegment(FootPoint, segment)) {
		//垂足在线段上
		segmentX = FootPoint.x;
		segmentY = FootPoint.y;
		return distancepointpoint(FootPoint.x, FootPoint.y, x, y);
	}
	else {
		//垂足不在线段上
		double dist1 = distancepointpoint(segment.start.x, segment.start.y, x,y);
		double dist2 = distancepointpoint(segment.end.x, segment.end.y, x, y);
		if (dist1 < dist2) {
			segmentX = segment.start.x;
			segmentY = segment.start.y;
			return dist1;
		}
		else {
			segmentX = segment.end.x;
			segmentY = segment.end.y;
			return dist2;
		}
	}
}



//VPro:
//1.polygonb在polygona内部时，距离为负值
//2.当存在多个点距离相同时，随机返回其中一个
//【疑问：相交怎么返回】
double InsMath::DistancePolygonPolygon(InsPolygon polygonA, InsPolygon polygonB, double& polygonAX, double& polygonAY, double& polygonBX, double& polygonBY) {
	polygonAX = 0;
	polygonAY = 0;
	polygonBX = 0;
	polygonBY = 0;
	//[1]polygonA为空
	if (polygonA.points.size()==0) {
		return  0;
	}
	//[2]polygonA包含一个点
	if (polygonA.points.size() == 1) {
		polygonAX = polygonA.points[0].x;
		polygonAY = polygonA.points[0].y;
		//
		return DistancePointPolygon(polygonAX, polygonAY, polygonB, polygonBX, polygonBY);
	}
	//[3]polygonA包含两个点
	if (polygonA.points.size() == 2) {
		polygonAX = polygonA.points[0].x;
		polygonAY = polygonA.points[0].y;
		//
		return DistanceSegmentPolygon(InsLineSegment(polygonA.points[0], polygonA.points[1]), polygonB, polygonAX, polygonAY, polygonBX, polygonBY);
	}
	//[4]polygonA包含两个以上点
	double distancemin = MaxDouble;
	InsLineSegment segment1;
	for (int i = 0; i < polygonA.points.size(); i++) {
		if (i == polygonA.points.size() - 1) {
			segment1.start = polygonA.points[i];
			segment1.end = polygonA.points[0];
		}
		else {
			segment1.start = polygonA.points[i];
			segment1.end = polygonA.points[i + 1];
		}
		//
		double polygonAX_temp, polygonAY_temp, polygonBX_temp, polygonBY_temp;
		double distancetemp = abs(DistanceSegmentPolygon(segment1, polygonB, polygonAX_temp, polygonAY_temp, polygonBX_temp, polygonBY_temp));
		//如果存在相交，直接退出
		if (abs(distancetemp) < Accurateness && abs(polygonAX_temp) < Accurateness && abs(polygonAY_temp) < Accurateness && abs(polygonBX_temp) < Accurateness && abs(polygonBY_temp) < Accurateness) {
			polygonAX = 0;
			polygonAY = 0;
			polygonBX = 0;
			polygonBY = 0;
			return 0;
		}
		if (distancetemp< distancemin) {
			polygonAX = polygonAX_temp;
			polygonAY = polygonAY_temp;
			polygonBX = polygonBX_temp;
			polygonBY = polygonBY_temp;
			distancemin = distancetemp;
		}
	}
	//如果存在互相包含的关系
	if (polygonB.points.size()>2 && (IfInPolygon(polygonA, polygonB.points.front()) || IfInPolygon(polygonB, polygonA.points.front()))) {
		return -distancemin;
	}
	else {
		return distancemin;
	}
}





//VPro:
//1.不相交，圆内：-线段与圆最小距离、线段上点、圆上点
//2.不相交，圆外：线段与圆最小距离、线段上点、圆上点
//3.其他：0，（0,0），（0,0）
double InsMath::DistanceSegmentCircle(InsLineSegment segment, InsCircle circle, double& segmentX, double& segmentY, double& circleX, double& circleY) {
	segmentX = 0;
	segmentY = 0;
	circleX = 0;
	circleY = 0;
	//计算线段两端点到圆心的距离
	int numpoints_t;
	double x0_t, y0_t, x1_t, y1_t;
	int flag = IntersectSegmentCircle(segment,circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
	//【1】相切或相交
	if (flag == true) {
		return 0;
	}
	//【2】线段在圆外
	double dist1 = distancepointpoint(segment.start, circle.center);
	double dist2 = distancepointpoint(segment.end, circle.center);
	if (dist1 > circle.radius) {
		vector<cv::Point2d> temppoints;
		double temp = distancelinecircle(InsLine(segment.start, segment.end), circle, temppoints);
		if (temppoints.size()>0 && onsegment(temppoints[0], segment)) {
			segmentX = temppoints[0].x;
			segmentY = temppoints[0].y;
			circleX = temppoints[1].x;
			circleY = temppoints[1].y;
			return temp;
		}
		else {
			if (dist1 <= dist2) {
				segmentX = segment.start.x;
				segmentY = segment.start.y;
				IntersectSegmentCircle(InsLineSegment(segment.start, circle.center), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
				circleX = x0_t;
				circleY = y0_t;
				return dist1 - circle.radius;
			}
			else {
				segmentX = segment.end.x;
				segmentY = segment.end.y;
				IntersectSegmentCircle(InsLineSegment(segment.end, circle.center), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
				circleX = x0_t;
				circleY = y0_t;
				return dist2 - circle.radius;
			}
		}
	}
	//【3】线段在圆内
	if (dist1 < circle.radius) {
		vector<cv::Point2d> temppoints;
		if (dist1 >= dist2) {
			segmentX = segment.start.x;
			segmentY = segment.start.y;
			intersectlinecircle(InsLine(segment.start, circle.center), circle, temppoints);
			if (distancepointpoint(temppoints[0], segment.start) < distancepointpoint(temppoints[1], segment.start)) {
				circleX = temppoints[0].x;
				circleY = temppoints[0].y;
			}
			else {
				circleX = temppoints[1].x;
				circleY = temppoints[1].y;
			}

			return -(circle.radius - dist1);
		}
		else {
			segmentX = segment.end.x;
			segmentY = segment.end.y;
			intersectlinecircle(InsLine(segment.end, circle.center), circle, temppoints);
			if (distancepointpoint(temppoints[0], segment.end) < distancepointpoint(temppoints[1], segment.end)) {
				circleX = temppoints[0].x;
				circleY = temppoints[0].y;
			}
			else {
				circleX = temppoints[1].x;
				circleY = temppoints[1].y;
			}

			return -(circle.radius - dist2);
		}
	}
	return 0;
}




//VPro:
//1.不相交，椭圆内：-线段与椭圆最小距离、线段上点、椭圆上点
//2.不相交，椭圆外：线段与椭圆最小距离、线段上点、椭圆上点
//3.其他：0，（0,0），（0,0）
double InsMath::DistanceSegmentEllipse(InsLineSegment segment, InsEllipse ellipse, double& segmentX, double& segmentY, double& ellipseX, double& ellipseY) {
	segmentX = 0;
	segmentY = 0;
	ellipseX = 0;
	ellipseY = 0;
	//【1】先判断线段和椭圆是不是相交，如果相交，距离为0
	int numpoints_t;
	double segmentX_t, segmentY_t, ellipseX_t, ellipseY_t;
	bool flag = IntersectSegmentEllipse(segment, ellipse, numpoints_t, segmentX_t, segmentY_t, ellipseX_t, ellipseY_t);
	if (flag != 0) {
		return 0;
	}
	//【2】如果不相交
	if (this->InsidePointEllipse(segment.start.x,segment.start.y, ellipse)) {
		//线段在椭圆内
		double pointtemp1_x, pointtemp1_y, pointtemp2_x, pointtemp2_y;
		double dist1 = DistancePointEllipse(segment.start.x, segment.start.y, ellipse, pointtemp1_x, pointtemp1_y);
		double dist2 = DistancePointEllipse( segment.end.x, segment.end.y, ellipse, pointtemp2_x, pointtemp2_y);
		if (dist1 < dist2) {
			segmentX = segment.end.x;
			segmentY = segment.end.y;
			ellipseX = pointtemp2_x;
			ellipseY = pointtemp2_y;
			return dist2;
		}
		else {
			segmentX = segment.start.x;
			segmentY = segment.start.y;
			ellipseX = pointtemp1_x;
			ellipseY = pointtemp1_y;
			return dist1;
		}

	}
	else {
		//线段在椭圆外
		double pointresultOnLinex, pointresultOnLiney, pointresultOnEllipsex, pointresultOnEllipsey;
		double mDistance = DistanceLineEllipse(InsLine(segment.start, segment.end), ellipse, pointresultOnLinex, pointresultOnLiney, pointresultOnEllipsex, pointresultOnEllipsey);
		if (onsegment(cv::Point2d(pointresultOnLinex, pointresultOnLiney), segment)) {
			//[1]如果点在线段上
			segmentX = pointresultOnLinex;
			segmentY = pointresultOnLiney;
			ellipseX = pointresultOnEllipsex;
			ellipseY = pointresultOnEllipsey;
			return mDistance;
		}
		else {
			//[2]如果点不在线段上
			double pointtemp1_x, pointtemp1_y, pointtemp2_x, pointtemp2_y;
			double dist1 = DistancePointEllipse(segment.start.x, segment.start.y, ellipse, pointtemp1_x, pointtemp1_y);
			double dist2 = DistancePointEllipse(segment.end.x, segment.end.y, ellipse, pointtemp2_x, pointtemp2_y);
			if (dist1 < dist2) {
				segmentX = segment.start.x;
				segmentY = segment.start.y;
				ellipseX = pointtemp1_x;
				ellipseY = pointtemp1_y;
			}
			else {
				segmentX = segment.end.x;
				segmentY = segment.end.y;
				ellipseX = pointtemp2_x;
				ellipseY = pointtemp2_y;
			}
			mDistance = min(dist1, dist2);
		}
		return mDistance;
	}
}




//VPro:
//1.平行：线段和直线之间的距离、线段上一点、直线上一点
//2.不相交：线段和直线之间的最小距离、线段上最近点、直线上最近点
//3.重合：0，（0,0），（0,0）
//4.相交：0，（0,0），（0,0）
double InsMath::DistanceSegmentLine(InsLineSegment segment, InsLine line, double& segmentX, double& segmentY, double& lineX, double& lineY) {
	segmentX = 0;
	segmentY = 0;
	lineX = 0;
	lineY = 0;
	//
	int numPoints_ll;
	double x_ll, y_ll;
	int flagtemp = IntersectSegmentLine(segment, line, numPoints_ll, x_ll, y_ll);
	//
	if (flagtemp == false) {
		flagtemp = IntersectLineLine(InsLine(segment.start, segment.end), line, numPoints_ll, x_ll, y_ll, y_ll);
		if (flagtemp == false) {
			//平行
			//返回点1：线段上的一个端点到直线的距离
			segmentX = segment.start.x;
			segmentY = segment.start.y;
			//返回点2：当前点到直线line上的垂足
			cv::Point2d pFoot = findfoot(line, segment.start);
			lineX = pFoot.x;
			lineY = pFoot.y;
			return(distancepointline(segment.start.x, segment.start.y, line));
		}
		else {
			//不平行
			double x1, y1, x2, y2;
            //
			double dist1 = DistancePointLine(segment.start.x, segment.start.y, line, x1, y1);
			double dist2 = DistancePointLine(segment.end.x, segment.end.y, line, x2, y2);
			//
			if (dist1 < dist2) {
				//返回点1：距离最近的端点
				segmentX = segment.start.x;
				segmentY = segment.start.y;
				//返回点2：端点到直线的垂足
				lineX = x1;
				lineY = y1;
				return dist1;
			}
			else {
				//返回点1：距离最近的端点
				segmentX = segment.end.x;
				segmentY = segment.end.y;
				//返回点2：端点到直线的垂足
				lineX = x2;
				lineY = y2;
				return dist2;
			}
		}
	}
	else {
		if (numPoints_ll == -1) {
			//共线
			return 0;
		}
		else {
			//相交
			return 0;
		}
	}
}




//VPro:
//1.线在polygon内部时，距离为负值
//2.当存在多个点距离相同时，随机返回其中一个
double InsMath::DistanceSegmentPolygon(InsLineSegment segment, InsPolygon polygon, double& segmentX, double& segmentY, double& polygonX, double& polygonY) {
	segmentX = 0;
	segmentY = 0;
	polygonX = 0;
	polygonY = 0;
	//[1]polygon为空
	if (polygon.points.size() == 0) {
		return 0;
	}
	//[2]polygon只有一个点
	if (polygon.points.size() == 1) {
		polygonX = polygon.points[0].x;
		polygonY = polygon.points[0].y;
		//
		cv::Point2d ptemp;
		double dist = distancepointsegment(polygonX, polygonY, segment, ptemp);
		segmentX = ptemp.x;
		segmentY = ptemp.y;
		return dist;
	}
	//[3]polygon只有两个点
	if (polygon.points.size() == 2) {
		double dist = DistanceSegmentSegment(segment, InsLineSegment(polygon.points[0], polygon.points[1]), segmentX,  segmentY, polygonX, polygonY);
		return dist;
	}
	//[4]polygon超过两个点
	double distancemin = MaxDouble;
	InsLineSegment line;
	for (int i = 0; i < polygon.points.size(); i++) {
		if (i == polygon.points.size() - 1) {
			line.start = polygon.points[i];
			line.end = polygon.points[0];
		}
		else {
			line.start = polygon.points[i];
			line.end = polygon.points[i + 1];
		}
		vector<cv::Point2d>  pointsnow;
		double segmentX__, segmentY__, polygonX__, polygonY__;
		double distancenow = DistanceSegmentSegment(segment, line, segmentX__, segmentY__, polygonX__, polygonY__);
		if (distancenow<Accurateness && segmentX__ < Accurateness && segmentY__ < Accurateness && polygonX__ < Accurateness && polygonY__ < Accurateness) {
			//如果存在相交，distance为0，直接返回
			segmentX = 0;
			segmentY = 0;
			polygonX = 0;
			polygonY = 0;
			return 0;
		}
		if (distancenow < distancemin) {
			distancemin = distancenow;
			//
			segmentX = segmentX__;
			segmentY = segmentY__;
			polygonX = polygonX__;
			polygonY = polygonY__;
		}
	}
	//判断线段在polygon的内部还是外部(因为已经排除了相交的可能性)
	if (IfInPolygon(polygon, segment.start)) {
		return -distancemin;
	}
	else {
		return distancemin;
	}
}



//VPro:
//1.平行并重叠：线段a和线段b之间的距离、线段a上一点、线段b上一点
//2.平行不重叠：线段a和线段b之间的最小距离、线段上最近点、直线上最近点
//2.不相交：线段a和线段b之间的最小距离、线段上最近点、直线上最近点
//3.重合：0，（0,0），（0,0）
//4.相交：0，（0,0），（0,0）
double InsMath::DistanceSegmentSegment(InsLineSegment segmentA, InsLineSegment segmentB, double& segmentAX, double& segmentAY, double& segmentBX, double& segmentBY) {
	segmentAX = 0;
	segmentAY = 0;
	segmentBX = 0;
	segmentBY = 0;
	//
	int numPoints_ll;
	double x_ll, y_ll, angle_ll;
	bool flagtemp = IntersectSegmentSegment(segmentA, segmentB, numPoints_ll, x_ll, y_ll);
	//
	if (flagtemp==false) {
		//平行或不相交
		cv::Point2d point1, point2, point3, point4;
		double dist1 = distancepointsegment(segmentA.start.x, segmentA.start.y, segmentB, point1);
		double dist2 = distancepointsegment(segmentA.end.x, segmentA.end.y, segmentB, point2);
		double dist3 = distancepointsegment(segmentB.start.x, segmentB.start.y, segmentA, point3);
		double dist4 = distancepointsegment(segmentB.end.x, segmentB.end.y, segmentA, point4);
		//
		int index = findMin({ dist1,dist2,dist3,dist4 });
		if (index == 0) {
			segmentAX = segmentA.start.x;
			segmentAY = segmentA.start.y;
			segmentBX = point1.x;
			segmentBY = point1.y;
			return dist1;

		}
		else if (index == 1) {
			segmentAX = segmentA.end.x;
			segmentAY = segmentA.end.y;
			segmentBX = point2.x;
			segmentBY = point2.y;
			return dist2;
		}
		else if (index == 2) {
			segmentAX = point3.x;
			segmentAY = point3.y;
			segmentBX = segmentB.start.x;
			segmentBY = segmentB.start.y;
			return dist3;
		}
		else {
			segmentAX = point4.x;
			segmentAY = point4.y;
			segmentBX = segmentB.end.x;
			segmentBY = segmentB.end.y;
			return dist4;
		}
	}
	else {
		if (numPoints_ll==-1) {
			//共线
			return 0;
		}
		else {
			//相交
			return 0;
		}
	}
}




//VPro:
//1.点在圆上或圆内：true
//2.点在圆外：false
int InsMath::InsidePointCircle(double x, double y, InsCircle circle){
	if (circle.radius-distancepointpoint(x, y, circle.center.x, circle.center.y)>
-1e-10) {
		return true;
	}
	else {
		return false;
	}
}




//VPro:
//1.点在椭圆上或椭圆内：true
//2.点在椭圆外：false
int InsMath::InsidePointEllipse(double x, double y, InsEllipse ellipse) {
	if (ellipse.RadiusL < Accurateness || ellipse.RadiusS < Accurateness) {
		return false;
	}

	//【实现1】
	// 计算点相对于椭圆中心的坐标，并考虑椭圆的旋转角度
	cv::Point2d delta = cv::Point2d(x,y) - ellipse.Center;

	double x1 = delta.x * cos(ellipse.angle) + delta.y * sin(ellipse.angle);
	double y1 = -delta.x * sin(ellipse.angle) + delta.y * cos(ellipse.angle);

	double result = (x1 * x1) / (ellipse.RadiusL * ellipse.RadiusL) + (y1 * y1) / (ellipse.RadiusS * ellipse.RadiusS);
	return result <= 1.0;  // 如果 result 小于等于 1，点在椭圆内部


	////【实现2】
	//double ellipse_x = ellipse.Center.x;
	//double ellipse_y = ellipse.Center.y;
	//double ellipse_r1 = ellipse.RadiusL;
	//double ellipse_r2 = ellipse.RadiusS;
	//double ellipse_angle = ellipse.angle;
	//vector<cv::Point> pointsellipse;
	//cv::ellipse2Poly(cv::Point(ellipse_x, ellipse_y), Size(ellipse_r1, ellipse_r2), RAD2DEG(ellipse_angle), 0, 360, 2, pointsellipse);
	////
	//int distance = cv::pointPolygonTest(pointsellipse, cv::Point2d(x, y), false);
	//if (distance > -Accurateness) {
	//	//在polygon内部
	//	return true;
	//}
	//else {
	//	//在polygon外部
	//	return false;
	//}
}




//VPro:
//1.同心：false，0，（0,0），（0,0）
//2.重合：true,-1，（0,0），（0,0）
//3.切：true,1,切点，（0,0）
//4.不相交：false，0，（0,0），（0,0）
//5.相交：true,2,交点1，交点2
int InsMath::IntersectCircleCircle(InsCircle circleA, InsCircle circleB, int& numPoints, double& x0, double& y0, double& x1, double& y1, double& x2, double& y2, double& x3, double& y3) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	x2 = 0;
	y2 = 0;
	x3 = 0;
	y3 = 0;
	double distance_cc = this->distancepointpoint(circleA.center.x, circleA.center.y, circleB.center.x, circleB.center.y);
	//情况1：同心
	if (distance_cc < Accurateness) {
		if (abs(circleA.radius - circleB.radius) < Accurateness) {
			//重合
			numPoints = -1;
			return true;
		}
		else {
			//不重合
			numPoints = 0;
			return false;
		}
	}
	//情况2：相切
	//外切
	if (abs(circleA.radius+circleB.radius- distance_cc)< Accurateness) {
		int numPoints_ll;
		double x_00, y_00, x_01, y_01;
		bool flagtemp = IntersectSegmentCircle(InsLineSegment(circleA.center, circleB.center), circleA, numPoints_ll, x_00, y_00, x_01, y_01);
		x0 = x_00;
		y0 = y_00;
		numPoints = 1;
		return true;
	}
	//内切
	if (abs(abs(circleA.radius - circleB.radius) - distance_cc) < Accurateness) {
		int numPoints_ll;
		double x_00, y_00, x_01, y_01;
		bool flagtemp = IntersectLineCircle(InsLine(circleA.center, circleB.center), circleA, numPoints_ll, x_00, y_00, x_01, y_01);
		//
		if ((distancepointpoint(circleA.center.x, circleA.center.y, x_00, y_00) + distancepointpoint(circleB.center.x, circleB.center.y, x_00, y_00)) <
			(distancepointpoint(circleA.center.x, circleA.center.y, x_01, y_01) + distancepointpoint(circleB.center.x, circleB.center.y, x_01, y_01))) {
			x0 = x_00;
			y0 = y_00;
		}
		else {
			x0 = x_01;
			y0 = y_01;
		}
		numPoints = 1;
		return true;
	}
	//情况3:相交、情况4：不相交
	vector<cv::Point2d> pointsintersection;
	bool flag = intersectcirclecircle(circleA, circleB,  pointsintersection);
	if (flag == true) {
		x0 = pointsintersection[0].x;
		y0 = pointsintersection[0].y;
		x1 = pointsintersection[1].x;
		y1 = pointsintersection[1].y;
		numPoints = 2;
	}
	return flag;
}





//VPro:
//1.不相交：false，0，（0,0），（0,0）
//2.切：true,1,切点，（0,0）
//3.相交：true,2,交点1，交点2
int InsMath::IntersectLineCircle(InsLine line, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	//
	vector<cv::Point2d> pointsintersection;
	bool flag = intersectlinecircle(line, circle, pointsintersection);
	//
	if (pointsintersection.size()==1) {
		//情况1：相切
		numPoints = 1;
		x0 = pointsintersection[0].x;
		y0 = pointsintersection[0].y;
	}
	else if (pointsintersection.size() == 2) {
		//情况2：相交
		numPoints = 2;
		x0 = pointsintersection[0].x;
		y0 = pointsintersection[0].y;
		x1 = pointsintersection[1].x;
		y1 = pointsintersection[1].y;
	}
	//
	return flag;
}




//VPro:
//1.不相交：false，0，（0,0），（0,0）
//2.切：true,1,切点，（0,0）
//3.相交：true,2,交点1，交点2


int InsMath::IntersectLineEllipse(InsLine line, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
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
	if (abs(newXStart- newXEnd)>1e-3) {
		//普通斜线
		double h = 0;
		double k = 0;
		double a = ellipse.RadiusL;
		double b = ellipse.RadiusS;
		//
		double m = (newYEnd - newYStart) / (newXEnd - newXStart);
		double c = -m * newXEnd + newYEnd;
		//
		double aamm = a * a * m * m;
		double bb = b * b;
		//
		double eps = c - k;
		double delta = c + m * h;
		double D = sqrt(aamm + bb - delta * delta - k * k + 2 * delta*k);
		double E = aamm + bb;
		if (E > 0 && std::isnan(D) == false) {
			double x0_ = (h*bb - m * a *a * eps + a * b*D) / E;
			double x1_ = (h*bb - m * a *a * eps - a * b*D) / E;
			double y0_ = (bb * delta + k * aamm + a * b*m*D) / E;
			double y1_ = (bb  * delta + k * aamm - a * b*m*D) / E;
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
	else {
		//平行于y轴竖线
		double delta = 1 - (newXStart*newXStart) / (ellipse.RadiusL*ellipse.RadiusL);
		if (delta<0) {
			return false;
		}
		else {
			double delta1 = sqrt(delta);
			if (delta1<1e-5) {
				//
				double x0_ = newXStart;
				double y0_ = 0;
				MapPoint(x0_, y0_, x0, y0, TranslationX, TranslationY, Rotation);
				//
				numPoints = 1;
				return true;
			}
			else {
				//
				double x0_ = newXStart;
				double y0_ = ellipse.RadiusS* delta1;
				MapPoint(x0_, y0_, x0, y0, TranslationX, TranslationY, Rotation);
				double x1_ = newXStart;
				double y1_ = -ellipse.RadiusS* delta1;
				MapPoint(x1_, y1_, x1, y1, TranslationX, TranslationY, Rotation);
				//
				numPoints = 2;
				return true;
			}
		}




		return false;
	}



	
}














//VPro:
//1.平行：false，0，（0,0）
//2.重合：true，-1，（0,0）
//3.相交：true，1，交点
int InsMath::IntersectLineLine(InsLine lineA, InsLine lineB, int& numPoints, double& x, double& y, double& angle) {
	double angle1= AngleLineLine(lineA, lineB);
    //double angle1 =lineA.angle-lineB.angle;
	x = 0;
	y = 0;
	numPoints = 0;
	//
	if (abs(angle1)<Accurateness) {
		if (abs((lineA.start.y- std::tan(lineA.angle)*lineA.start.x)-(lineB.start.y - std::tan(lineB.angle)*lineB.start.x))< Accurateness) {
			//共线
			numPoints = -1;
			angle = angle1;
			return 1;
		}
		else {
			//平行
			numPoints = 0;
			angle = angle1;
			return 0;
		}
	}
	else {
		//【1】直线相交
		//cv::Point2d lineAend = lineA.getEnd();
		//cv::Point2d lineBend = lineB.getEnd();
		////
		//double A1 = lineAend.y - lineA.start.y;
		//double B1 = lineA.start.x - lineAend.x;
		//double C1 = (lineA.start.y - lineAend.y)*lineA.start.x + (lineAend.x - lineA.start.x)*lineA.start.y;
		////
		//double A2 = lineBend.y - lineB.start.y;
		//double B2 = lineB.start.x - lineBend.x;
		//double C2 = (lineB.start.y - lineBend.y)*lineB.start.x + (lineBend.x - lineB.start.x)*lineB.start.y;
	 //   //
		//double D = (A1*B2 - A2 * B1);
		////
		//numPoints = 1;
		//x = (B1*C2 - B2 * C1) / D;
		//y = (A2*C1 - A1 * C2) / D;
		//

		//【2】
		cv::Point2d lineAend = lineA.getEnd();
		cv::Point2d lineBend = lineB.getEnd();
		float a1 = lineAend.y - lineA.start.y;
		float b1 = lineA.start.x - lineAend.x;
		float c1 = lineA.start.x*lineAend.y - lineAend.x*lineA.start.y;
		float a2 = lineBend.y - lineB.start.y;
		float b2 = lineB.start.x - lineBend.x;
		float c2 = lineB.start.x*lineBend.y - lineBend.x*lineB.start.y;
		float det = a1 * b2 - a2 * b1;
		x = (c1*b2 - c2 * b1) / det;
		y = (a1*c2 - a2 * c1) / det;
		numPoints = 1;


		angle = angle1;
		return 1;
	}
}



//VPro:
//1.不相交：false，0，（0,0），（0,0）
//2.切：true,1,切点，（0,0）
//3.相交且端点在圆上：true,1,交点，（0,0）
//4.Straddle：true,1,交点1，（0,0）
//5.相交：true,2,交点1，交点2
int InsMath::IntersectSegmentCircle(InsLineSegment segment, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	//
	int numpoints_t;
	double x0_t, y0_t, x1_t, y1_t;
	int flag = this->IntersectLineCircle(InsLine(segment.start, segment.end), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
	//
	if (flag ==0) {
		//所在直线与圆不相交
		numpoints_t = 0;
		return 0;
	}
	if (flag !=0 && numpoints_t==1) {
		//所在直线与圆相切
		if (onsegment(cv::Point2d(x0_t, y0_t), segment)) {
			//如果切点在线段上
			x0 = x0_t;
			y0 = y0_t;
			numPoints = 1;
			return 1;
		}
		else {
			//如果切点不在线段上
			numpoints_t = 0;
			return 0;
		}
	}
	if (flag != 0 && numpoints_t == 2) {
		//所在直线与圆相交
		int flag0 = onsegment(cv::Point2d(x0_t, y0_t), segment);
		int flag1 = onsegment(cv::Point2d(x1_t, y1_t), segment);
		if (flag0==0 && flag1!=0) {
			x0 = x1_t;
			y0 = y1_t;
			numPoints = 1;
			return 1;
		}
		else if (flag0 != 0 && flag1 == 0) {
			x0 = x0_t;
			y0 = y0_t;
			numPoints = 1;
			return 1;
		}
		else if (flag0 == 0 && flag1 == 0) {
			numPoints = 0;
			return 0;
		}
		else {
			x0 = x0_t;
			y0 = y0_t;
			x1 = x1_t;
			y1 = y1_t;
			numPoints = 2;
			return 1;
		}
	}
	return 0;
}



//VPro:
//1.不相交：false，0，（0,0），（0,0）
//2.切：true,1,切点，（0,0）
//3.相交且端点在椭圆上：true,1,交点，（0,0）
//4.Straddle：true,1,交点1，（0,0）
//5.相交：true,2,交点1，交点2
int InsMath::IntersectSegmentEllipse(InsLineSegment segment, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	//
	int numpoints_t;
	double x0_t, y0_t, x1_t, y1_t;
	int flag = this->IntersectLineEllipse(InsLine(segment.start, segment.end), ellipse, numpoints_t, x0_t, y0_t, x1_t, y1_t);
	//
	if (flag == 0) {
		//所在直线与椭圆不相交
		numpoints_t = 0;
		return 0;
	}
	if (flag != 0 && numpoints_t == 1) {
		//所在直线与椭圆相切
		if (onsegment(cv::Point2d(x0_t, y0_t), segment)) {
			//如果切点在线段上
			x0 = x0_t;
			y0 = y0_t;
			numPoints = 1;
			return 1;
		}
		else {
			//如果切点不在线段上
			numpoints_t = 0;
			return 0;
		}
	}
	if (flag != 0 && numpoints_t == 2) {
		//所在直线与椭圆相交
		int flag0 = onsegment(cv::Point2d(x0_t, y0_t), segment);
		int flag1 = onsegment(cv::Point2d(x1_t, y1_t), segment);
		if (flag0 == 0 && flag1 != 0) {
			x0 = x1_t;
			y0 = y1_t;
			numPoints = 1;
			return 1;
		}
		else if (flag0 != 0 && flag1 == 0) {
			x0 = x0_t;
			y0 = y0_t;
			numPoints = 1;
			return 1;
		}
		else if (flag0 == 0 && flag1 == 0) {
			numPoints = 0;
			return 0;
		}
		else {
			x0 = x0_t;
			y0 = y0_t;
			x1 = x1_t;
			y1 = y1_t;
			numPoints = 2;
			return 1;
		}
	}
	return 0;
}





//VPro:
//1.平行：false，0，（0,0）
//2.不相交：false，0，（0,0）
//2.重合：true，-1，（0,0）
//3.相交：true，1，交点
int InsMath::IntersectSegmentLine(InsLineSegment segment, InsLine line, int& numPoints, double& x, double& y) {
	x = 0;
	y = 0;
	numPoints = 0;
	//
	int numPoints_ll;
	double x_ll, y_ll, angle_ll;
	int flagtemp = IntersectLineLine(InsLine(segment.start, segment.end), line, numPoints_ll, x_ll, y_ll, angle_ll);
	//
	if (flagtemp==0) {
		//平行
		numPoints = 0;
		return 0;
	}
	else {
		if (numPoints_ll == -1) {
			//共线
			numPoints = -1;
			return 1;
		}
		else {
			//判断交点在不在线段上
			//[算法1]
			if (onsegment(cv::Point2d(x_ll, y_ll), segment)) {
				//交点在线段上
				x = x_ll;
				y = y_ll;
				numPoints = 1;
				return 1;
			}
			else {
				numPoints = 0;
				return 0;
			}

			//[算法2]
			//if ((x_ll<=segment.start.x && x_ll >= segment.start.x) || (x_ll >= segment.start.x && x_ll <= segment.start.x)) {
			//	//交点在线段上
			//	x = x_ll;
			//	y = y_ll;
			//	numPoints = 1;
			//	return 1;
			//}
			//else {
			//	numPoints = 0;
			//	return 0;
			//}
		}
	}
	return false;
}





//VPro:
//1.平行并重叠：false，0，（0,0）
//2.平行不重叠：false，0，（0,0）
//2.不相交：false，0，（0,0）
//3.重合：true，-1，（0,0）
//4.相交：true，1，交点
int InsMath::IntersectSegmentSegment(InsLineSegment segmentA, InsLineSegment segmentB, int& numPoints, double& x, double& y) {
	x = 0;
	y = 0;
	numPoints = 0;
	//
	int numPoints_ll;
	double x_ll, y_ll, angle_ll;
	int flagtemp = IntersectLineLine(InsLine(segmentA.start, segmentA.end), InsLine(segmentB.start, segmentB.end), numPoints_ll, x_ll, y_ll, angle_ll);
	//
	if (flagtemp == 0) {
		//所在直线平行
		numPoints = 0;
		return 0;
	}
	else {
		if (numPoints_ll == -1) {
			//所在直线共线
			if ((segmentB.start.x >= segmentA.start.x && segmentB.start.x <= segmentA.end.x) ||
				(segmentB.start.x >= segmentA.end.x && segmentB.start.x <= segmentA.start.x) ||
				(segmentB.end.x >= segmentA.start.x && segmentB.end.x <= segmentA.end.x) ||
				(segmentB.end.x >= segmentA.end.x && segmentB.end.x <= segmentA.start.x)) {
				//两线段存在重合
				numPoints = -1;
				return 1;
			}
			else {
				//两线段不存在重合
				numPoints = 0;
				return 0;
			}
		}
		else {
			//所在直线相交
			//判断交点在不在线段上
			if (onsegment(cv::Point2d(x_ll, y_ll), segmentA) && onsegment(cv::Point2d(x_ll, y_ll), segmentB)) {
				//交点在线段上
				x = x_ll;
				y = y_ll;
				numPoints = 1;
				return 1;
			}
			else {
				numPoints = 0;
				return 0;
			}
		}
	}
	return 0;
}





int InsMath::IsCircle(InsEllipse ellipse, double radiothresh, InsCircle& circletrans) {
	if (ellipse.RadiusL<Accurateness || ellipse.RadiusS < Accurateness || radiothresh<0) {
		circletrans.center.x = 0;
		circletrans.center.y = 0;
		circletrans.radius = 0;
		return 0;
	}
	if (abs(ellipse.RadiusL- ellipse.RadiusS)/min(ellipse.RadiusL, ellipse.RadiusS)< radiothresh) {
		circletrans.center.x = ellipse.Center.x;
		circletrans.center.y = ellipse.Center.y;
		circletrans.radius = ellipse.RadiusL;
		return 1;
	}
	else {
		circletrans.center.x = 0;
		circletrans.center.y = 0;
		circletrans.radius = 0;
		return 0;
	}
}







int InsMath::Boundingbox_Polygon(InsPolygon InputPolygon, InsRectangle& boundingbox) {
	//
	boundingbox.x = -1;
	boundingbox.y = -1;
	boundingbox.width = -1;
	boundingbox.height = -1;
	//
	if (InputPolygon.points.size() < 1) {
		return 0;
	}
	double rect_x_start = InputPolygon.points[0].x;
	double rect_y_start = InputPolygon.points[0].y;
	double rect_x_end = InputPolygon.points[0].x;
	double rect_y_end = InputPolygon.points[0].y;
	for (int i = 0; i < InputPolygon.points.size(); i++) {
		if (InputPolygon.points[i].x < rect_x_start) {
			rect_x_start = InputPolygon.points[i].x;
		}
		if (InputPolygon.points[i].y < rect_y_start) {
			rect_y_start = InputPolygon.points[i].y;
		}
		if (InputPolygon.points[i].x > rect_x_end) {
			rect_x_end = InputPolygon.points[i].x;
		}
		if (InputPolygon.points[i].y > rect_y_end) {
			rect_y_end = InputPolygon.points[i].y;
		}
	}
	//
	boundingbox.x = rect_x_start;
	boundingbox.y = rect_y_start;
	boundingbox.width = rect_x_end - rect_x_start;
	boundingbox.height = rect_y_end - rect_y_start;
	//
	return 1;
}

int InsMath::Boundingbox_RectangleAffine(InsRectangleAffine InputRotatedRect, InsRectangle& boundingbox) {
	//
	boundingbox.x = -1;
	boundingbox.y = -1;
	boundingbox.width = -1;
	boundingbox.height = -1;
	//
	if (InputRotatedRect.width<Accurateness || InputRotatedRect.height < Accurateness) {
		return 0;
	}
	//
	vector<cv::Point2f> pointsrect = points_InsRectangleAffine(InputRotatedRect);
	if (pointsrect.size()<1) {
		return 0;
	}
	//
	double rect_x_start = pointsrect[0].x;
	double rect_y_start = pointsrect[0].y;
	double rect_x_end = pointsrect[0].x;
	double rect_y_end = pointsrect[0].y;
	for (int i = 0; i < pointsrect.size(); i++) {
		if (pointsrect[i].x < rect_x_start) {
			rect_x_start = pointsrect[i].x;
		}
		if (pointsrect[i].y < rect_y_start) {
			rect_y_start = pointsrect[i].y;
		}
		if (pointsrect[i].x > rect_x_end) {
			rect_x_end = pointsrect[i].x;
		}
		if (pointsrect[i].y > rect_y_end) {
			rect_y_end = pointsrect[i].y;
		}
	}
	//
	boundingbox.x = rect_x_start;
	boundingbox.y = rect_y_start;
	boundingbox.width = rect_x_end - rect_x_start;
	boundingbox.height = rect_y_end - rect_y_start;
	//
	return 1;
}

int InsMath::Boundingbox_Ellipse(InsEllipse InputEllipse, InsRectangle& boundingbox) {
	//cv::Mat image(1000, 1000, CV_8UC1, Scalar(0));
	//cv::ellipse(image, InputEllipse.Center, Size(InputEllipse.RadiusL, InputEllipse.RadiusS),
	//	RAD2DEG(InputEllipse.angle), 0, 360, 255, 1, LINE_8);

	//
	boundingbox.x = -1;
	boundingbox.y = -1;
	boundingbox.width = -1;
	boundingbox.height = -1;
	//
	if (InputEllipse.RadiusL < Accurateness || InputEllipse.RadiusS < Accurateness) {
		return 0;
	}
	//
	vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(InputEllipse.Center, cv::Size2f(InputEllipse.RadiusL * 2, InputEllipse.RadiusS * 2), RAD2DEG(InputEllipse.angle)));
	double Minx, Miny, Maxx, Maxy;
	Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
	Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
	Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
	Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


	//cv::line(image, pointsellipse[0], pointsellipse[1], 128, 1);
	//cv::line(image, pointsellipse[1], pointsellipse[2], 128, 1);
	//cv::line(image, pointsellipse[2], pointsellipse[3], 128, 1);
	//cv::line(image, pointsellipse[3], pointsellipse[0], 128, 1);
	//DrawCrosses(image, { pointsellipse[0],pointsellipse[1],pointsellipse[2],pointsellipse[3] }, 90, 10, 255, 1);


	//
	double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
	InsLine linelefttemp(Minx, 0, PI / 2);
	InsLine linetoptemp(0, Miny, 0);
	//
	double ellipseX, ellipseY;
	double distanceleft = distancelineellipse_ROI(linelefttemp, InputEllipse, ellipseX, ellipseY);
	rect_x_start = ellipseX;
	double distancetop = distancelineellipse_ROI(linetoptemp, InputEllipse, ellipseX, ellipseY);
	rect_y_start = ellipseY;
	//
	boundingbox.x = rect_x_start;
	boundingbox.y = rect_y_start;
	boundingbox.width = (InputEllipse.Center.x - boundingbox.x) * 2;
	boundingbox.height = (InputEllipse.Center.y - boundingbox.y) * 2;
	//
	return 1;

}


int InsMath::Boundingbox_CircularAnnulusSection(InsCircularAnnulusSection InputCircularArc, InsRectangle& boundingbox) {
	//[0]
	boundingbox.x = -1;
	boundingbox.y = -1;
	boundingbox.width = -1;
	boundingbox.height = -1;
	//
	if (InputCircularArc.radiusspan < 0 || abs(InputCircularArc.radiusspan - 1) < Accurateness || InputCircularArc.radius < 0) {
		return false;
	}


	//[1]
	double x = InputCircularArc.x;
	double y = InputCircularArc.y;
	double radiusinside, radiusoutside;
	if (InputCircularArc.radiusspan > 1) {
		radiusoutside = InputCircularArc.radius*InputCircularArc.radiusspan;
		radiusinside = InputCircularArc.radius;

	}
	else {
		radiusoutside = InputCircularArc.radius;
		radiusinside = InputCircularArc.radius*InputCircularArc.radiusspan;
	}
	double anglestart, anglespan, angleend;
	if (InputCircularArc.angleSpan > 0) {
		anglestart = normalizeAngle_2PI(InputCircularArc.angleStart);
		anglespan = InputCircularArc.angleSpan;
		angleend = anglestart + anglespan;
	}
	else {
		anglestart = normalizeAngle_2PI(InputCircularArc.angleStart + InputCircularArc.angleSpan);
		anglespan = -InputCircularArc.angleSpan;
		angleend = anglestart + anglespan;
	}
	//[2]
	if ((radiusoutside - radiusinside) < Accurateness || anglespan < Accurateness) {
		return 0;
	}
	//[3]
	if (anglespan >= PI * 2) {
		//结果为外圆外接矩形
		this->Boundingbox_Ellipse(InsEllipse(x, y, radiusoutside, radiusoutside, 0), boundingbox);
	}
	else {
		//[3-1]
		vector<cv::Point2f> Featurepoints;      //特征点
		//
		if ((0 > anglestart && 0 < angleend) || (twoPI > anglestart && twoPI < angleend)) {
			Featurepoints.emplace_back(x + radiusoutside, y);
		}
		if ((halfPI > anglestart && halfPI < angleend) || (halfPI + twoPI > anglestart && halfPI + twoPI < angleend)) {
			Featurepoints.emplace_back(x, y + radiusoutside);
		}
		if ((PI > anglestart && PI < angleend) || (PI + twoPI > anglestart && PI + twoPI < angleend)) {
			Featurepoints.emplace_back(x - radiusoutside, y);
		}
		if ((halfPI * 3 > anglestart && halfPI * 3 < angleend) || (halfPI * 3 + twoPI > anglestart && halfPI * 3 + twoPI < angleend)) {
			Featurepoints.emplace_back(x, y - radiusoutside);
		}
		//[3-2]
		angleend = this->normalizeAngle_2PI(angleend);
		//[3-3]
		InsCircle circleoutside(x, y, radiusoutside);
		int numpoint;
		double x0, y0, x1, y1;
		this->IntersectLineCircle(InsLine(cv::Point2d(x, y), anglestart), circleoutside, numpoint, x0, y0, x1, y1);
		if (anglestart < halfPI) {
			if (x0 > x1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else if (anglestart < PI) {
			if (y0 > y1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else if (anglestart < halfPI * 3) {
			if (x0 < x1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else {
			if (y0 < y1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		//
		this->IntersectLineCircle(InsLine(cv::Point2d(x, y), angleend), circleoutside, numpoint, x0, y0, x1, y1);
		if (angleend < halfPI) {
			if (x0 > x1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else if (angleend < PI) {
			if (y0 > y1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else if (angleend < halfPI * 3) {
			if (x0 < x1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		else {
			if (y0 < y1) {
				Featurepoints.emplace_back(x0, y0);
			}
			else {
				Featurepoints.emplace_back(x1, y1);
			}
		}
		//[3-4]
		if (radiusinside < Accurateness) {
			//扇形
			Featurepoints.emplace_back(x, y);
		}
		else {
			InsCircle circleinside(x, y, radiusinside);
			//
			this->IntersectLineCircle(InsLine(cv::Point2d(x, y), anglestart), circleinside, numpoint, x0, y0, x1, y1);
			if (anglestart < halfPI) {
				if (x0 > x1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else if (anglestart < PI) {
				if (y0 > y1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else if (anglestart < halfPI * 3) {
				if (x0 < x1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else {
				if (y0 < y1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			//
			this->IntersectLineCircle(InsLine(cv::Point2d(x, y), angleend), circleinside, numpoint, x0, y0, x1, y1);
			if (angleend < halfPI) {
				if (x0 > x1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else if (angleend < PI) {
				if (y0 > y1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else if (angleend < halfPI * 3) {
				if (x0 < x1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
			else {
				if (y0 < y1) {
					Featurepoints.emplace_back(x0, y0);
				}
				else {
					Featurepoints.emplace_back(x1, y1);
				}
			}
		}
		//[3-5]
		InsPolygon polygon(Featurepoints);
		return this->Boundingbox_Polygon(polygon, boundingbox);
	}
	return 1;
}










//int InsMath::Boundingbox_EllipticalAnnulusSection(InsEllipticalAnnulusSection InputEllipticalArc, InsRectangle& boundingbox) {
//	//[0]
//	boundingbox.x = -1;
//	boundingbox.y = -1;
//	boundingbox.width = -1;
//	boundingbox.height = -1;
//
//
//
//	//测试代码:绘制椭圆环
//	double x_ = InputEllipticalArc.x;
//	double y_ = InputEllipticalArc.y;
//	double radiusinsidel_, radiusoutsidel_;
//	double radiusinsides_, radiusoutsides_;
//	if (InputEllipticalArc.radiusspan > 1) {
//		radiusoutsidel_ = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
//		radiusinsidel_ = InputEllipticalArc.radiusl;
//		//
//		radiusoutsides_ = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
//		radiusinsides_ = InputEllipticalArc.radiuss;
//	}
//	else {
//		radiusoutsidel_ = InputEllipticalArc.radiusl;
//		radiusinsidel_ = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
//		//
//		radiusoutsides_ = InputEllipticalArc.radiuss;
//		radiusinsides_ = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
//	}
//	double anglestart_ = RAD2DEG(InputEllipticalArc.angleStart);
//	double angleSpan_ = RAD2DEG(InputEllipticalArc.angleSpan);
//	if (abs(angleSpan_) < 1 && abs(angleSpan_) > 0.01) {
//		if (angleSpan_ > 0) {
//			angleSpan_ = 1;
//		}
//		else {
//			angleSpan_ = -1;
//		}
//	}
//	double angleend_ = anglestart_ + angleSpan_;
//
//
//	int height = y_ + radiusoutsidel_;
//	int width = x_ + radiusoutsidel_;
//	Mat imagedisp = cv::Mat::zeros(height, width, CV_8UC1);
//	cv::ellipse(imagedisp, Point2d(x_, y_), Size(radiusoutsidel_, radiusoutsides_),
//		RAD2DEG(InputEllipticalArc.angle), anglestart_, angleend_, 1, FILLED, LINE_8);
//	cv::ellipse(imagedisp, Point2d(x_, y_), Size(radiusinsidel_, radiusinsides_),
//		RAD2DEG(InputEllipticalArc.angle), 0, 360, 0, FILLED, LINE_8);
//
//	cv::Rect r = cv::boundingRect(imagedisp);
//
//	boundingbox = InsRectangle(r);
//	return true;
//
//
//
//
//
//	//////测试代码:绘制外层
//	//cv::Mat imagedispoutside(1000, 1000, CV_8UC1, Scalar(0));
//	//cv::ellipse(imagedispoutside, Point2d(x_, y_), Size(radiusoutsidel_, radiusoutsides_),
//	//	RAD2DEG(InputEllipticalArc.angle), 0,360, 1, FILLED, LINE_8);
//	//cv::Rect r02 = boundingRect(imagedispoutside);
//	////测试代码:绘制内层
//	//cv::Mat imagedispinside(1000, 1000, CV_8UC1, Scalar(0));
//	//cv::ellipse(imagedispinside, Point2d(x_, y_), Size(radiusinsidel_, radiusinsides_),
//	//	RAD2DEG(InputEllipticalArc.angle), 0, 360, 1, FILLED, LINE_8);
//	//cv::Rect r03 = boundingRect(imagedispinside);
//	//DrawLineIns_gray(imagedisp, InsLine(cv::Point2d(x, y), anglestart), 2);
//	//DrawLineIns_gray(imagedisp, InsLine(cv::Point2d(x, y), angleend), 2);
//
//
//
//
//
//
//
//	//[0]
//	if (InputEllipticalArc.radiusl < 0 || InputEllipticalArc.radiuss < 0 || InputEllipticalArc.radiusspan < 0 || abs(InputEllipticalArc.radiusspan - 1) < Accurateness) {
//		return false;
//	}
//	double x = InputEllipticalArc.x;
//	double y = InputEllipticalArc.y;
//	double radiusinsidel, radiusoutsidel;
//	double radiusinsides, radiusoutsides;
//	if (InputEllipticalArc.radiusspan > 1) {
//		radiusoutsidel = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
//		radiusinsidel = InputEllipticalArc.radiusl;
//
//		radiusoutsides = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
//		radiusinsides = InputEllipticalArc.radiuss;
//	}
//	else {
//		radiusinsidel = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
//		radiusoutsidel = InputEllipticalArc.radiusl;
//
//		radiusinsides = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
//		radiusoutsides = InputEllipticalArc.radiuss;
//	}
//	double anglestart__ = RAD2DEG(InputEllipticalArc.angleStart);
//	double angleSpan__ = RAD2DEG(InputEllipticalArc.angleSpan);
//	if (abs(angleSpan__) < 1 && abs(angleSpan__) > 0.01) {
//		if (angleSpan__ > 0) {
//			angleSpan__ = 1;
//		}
//		else {
//			angleSpan__ = -1;
//		}
//	}
//	//
//	double anglestart, anglespan, angleend;
//	if (angleSpan__ > 0) {
//		anglestart = normalizeAngle_2PI(DEG2RAD(anglestart__)+ InputEllipticalArc.angle);
//		anglespan = DEG2RAD(angleSpan__);
//		angleend = anglestart + anglespan;
//	}
//	else {
//		anglestart = normalizeAngle_2PI(DEG2RAD(anglestart__ + angleSpan__)+InputEllipticalArc.angle);
//		anglespan = -DEG2RAD(angleSpan__);
//		angleend = anglestart + anglespan;
//	}
//	//
//
//
//
//
//	//cv::ellipse(imagedisp, Point2d(x, y), Size(radiusoutsidel_, radiusoutsides_),
//	//	RAD2DEG(InputEllipticalArc.angle), RAD2DEG(anglestart), RAD2DEG(angleend), 1, FILLED, LINE_8);
//	//cv::ellipse(imagedisp, Point2d(x, y), Size(radiusinsidel_, radiusinsides_),
//	//	RAD2DEG(InputEllipticalArc.angle), 0, 360, 0, FILLED, LINE_8);
//
//	//cv::ellipse(imagedisp, Point2d(x_, y_), Size(radiusoutsidel_, radiusoutsides_),
//	//	RAD2DEG(InputEllipticalArc.angle), 0, 360, 1, 1, LINE_8);
//	//DrawLineIns_gray(imagedisp, InsLine(x,y, RAD2DEG(anglestart)), 2);
//	//DrawLineIns_gray(imagedisp, InsLine(x, y, RAD2DEG(angleend)), 2);
//
//	//DrawLineIns_gray(imagedisp, InsLine(x, y, InputEllipticalArc.angle), 2);
//	//DrawLineIns_gray(imagedisp, InsLine(x, y, InputEllipticalArc.angle+halfPI), 2);
//
//
//	//[1]
//	InsEllipse ellipseoutside(x, y, radiusoutsidel, radiusoutsides, InputEllipticalArc.angle);
//	InsRectangle boundingboxellipse;
//	Boundingbox_Ellipse(ellipseoutside, boundingboxellipse);
//	//[2]
//	vector<cv::Point2d> Featurepoints_bounding;
//	vector<double> Featureangles_bounding;
//	//
//	InsLine l1(boundingboxellipse.x + boundingboxellipse.width - 0.01, boundingboxellipse.y, PI / 2);   //右
//	InsLine l2(boundingboxellipse.x, boundingboxellipse.y + boundingboxellipse.height - 0.01, 0);       //下
//	InsLine l3(boundingboxellipse.x + 0.01, boundingboxellipse.y, PI / 2);                              //左
//	InsLine l4(boundingboxellipse.x, boundingboxellipse.y + 0.01, 0);                                   //上
//
//
//
//
//
//
//	//DrawLineIns_gray(imagedisp, l1, 2);
//	//DrawLineIns_gray(imagedisp, l2, 3);
//	//DrawLineIns_gray(imagedisp, l3, 4);
//	//DrawLineIns_gray(imagedisp, l4, 5);
//
//
//
//
//
//	//
//	int numPoints;
//	double x0, y0, x1, y1;
//	this->IntersectLineEllipse(l1, ellipseoutside, numPoints, x0, y0, x1, y1);
//	Featurepoints_bounding.emplace_back(x0, y0);
//	Featureangles_bounding.push_back(normalizeAngle_2PI(this->AnglePointPoint(x, y, x0, y0)));
//
//	this->IntersectLineEllipse(l2, ellipseoutside, numPoints, x0, y0, x1, y1);
//	Featurepoints_bounding.emplace_back(x0, y0);
//	Featureangles_bounding.push_back(normalizeAngle_2PI(this->AnglePointPoint(x, y, x0, y0)));
//
//	this->IntersectLineEllipse(l3, ellipseoutside, numPoints, x0, y0, x1, y1);
//	Featurepoints_bounding.emplace_back(x0, y0);
//	Featureangles_bounding.push_back(normalizeAngle_2PI(this->AnglePointPoint(x, y, x0, y0)));
//
//	this->IntersectLineEllipse(l4, ellipseoutside, numPoints, x0, y0, x1, y1);
//	Featurepoints_bounding.emplace_back(x0, y0);
//	Featureangles_bounding.push_back(normalizeAngle_2PI(this->AnglePointPoint(x, y, x0, y0)));
//
//
//
//	//DrawCrosses(imagedisp, Featurepoints_bounding,90,10,5,1);
//
//
//
//
//
//
//	//[3]
//	if (anglespan >= PI * 2) {
//		//结果为外椭圆外接矩形
//		this->Boundingbox_Ellipse(InsEllipse(x, y, radiusoutsidel, radiusoutsides, 0), boundingbox);
//	}
//	else {
//		//[3-1]
//		vector<cv::Point2f> Featurepoints;      //特征点
//		//
//		if ((Featureangles_bounding[0] > anglestart && Featureangles_bounding[0] < angleend) || (Featureangles_bounding[0] + twoPI > anglestart && Featureangles_bounding[0] + twoPI < angleend)) {
//			Featurepoints.emplace_back(Featurepoints_bounding[0]);
//		}
//		if ((Featureangles_bounding[1] > anglestart && Featureangles_bounding[1] < angleend) || (Featureangles_bounding[1] + twoPI > anglestart && Featureangles_bounding[1] + twoPI < angleend)) {
//			Featurepoints.emplace_back(Featurepoints_bounding[1]);
//		}
//		if ((Featureangles_bounding[2] > anglestart && Featureangles_bounding[2] < angleend) || (Featureangles_bounding[2] + twoPI > anglestart && Featureangles_bounding[2] + twoPI < angleend)) {
//			Featurepoints.emplace_back(Featurepoints_bounding[2]);
//		}
//		if ((Featureangles_bounding[3] > anglestart && Featureangles_bounding[3] < angleend) || (Featureangles_bounding[3] + twoPI > anglestart && Featureangles_bounding[3] + twoPI < angleend)) {
//			Featurepoints.emplace_back(Featurepoints_bounding[3]);
//		}
//		//[3-2]
//		angleend = this->normalizeAngle_2PI(angleend);
//		//[3-3]
//
//
//
//
//
//
//
//		int numpoint;
//		double x0, y0, x1, y1;
//		this->IntersectLineEllipse(InsLine(cv::Point2d(x, y), anglestart), ellipseoutside, numpoint, x0, y0, x1, y1);
//		if (anglestart < halfPI) {
//			if (x0 > x1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else if (anglestart < PI) {
//			if (y0 > y1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else if (anglestart < halfPI * 3) {
//			if (x0 < x1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else {
//			if (y0 < y1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		//
//		this->IntersectLineEllipse(InsLine(cv::Point2d(x, y), angleend), ellipseoutside, numpoint, x0, y0, x1, y1);
//		if (angleend < halfPI) {
//			if (x0 > x1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else if (angleend < PI) {
//			if (y0 > y1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else if (angleend < halfPI * 3) {
//			if (x0 < x1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		else {
//			if (y0 < y1) {
//				Featurepoints.emplace_back(x0, y0);
//			}
//			else {
//				Featurepoints.emplace_back(x1, y1);
//			}
//		}
//		//[3-4]
//		if (InputEllipticalArc.radiusspan < Accurateness) {
//			//扇形
//			Featurepoints.emplace_back(x, y);
//		}
//		else {
//			InsEllipse ellipseinside(x, y, radiusinsidel, radiusinsides, InputEllipticalArc.angle);
//			//
//			this->IntersectLineEllipse(InsLine(cv::Point2d(x, y), anglestart), ellipseinside, numpoint, x0, y0, x1, y1);
//			if (anglestart < halfPI) {
//				if (x0 > x1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else if (anglestart < PI) {
//				if (y0 > y1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else if (anglestart < halfPI * 3) {
//				if (x0 < x1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else {
//				if (y0 < y1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			//
//			this->IntersectLineEllipse(InsLine(cv::Point2d(x, y), angleend), ellipseinside, numpoint, x0, y0, x1, y1);
//			if (angleend < halfPI) {
//				if (x0 > x1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else if (angleend < PI) {
//				if (y0 > y1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else if (angleend < halfPI * 3) {
//				if (x0 < x1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//			else {
//				if (y0 < y1) {
//					Featurepoints.emplace_back(x0, y0);
//				}
//				else {
//					Featurepoints.emplace_back(x1, y1);
//				}
//			}
//		}
//		//[3-5]
//		InsPolygon polygon(Featurepoints);
//		int flagpp  = this->Boundingbox_Polygon(polygon, boundingbox);
//
//
//
//
//
//		//DrawRectangle_gray(imagedisp,cv::RotatedRect(cv::Point2f(boundingbox.x+0.5*boundingbox.width, boundingbox.y + 0.5*boundingbox.height),cv::Size2f(boundingbox.width, boundingbox.height), 0),6,1);
//
//
//
//
//		return flagpp;
//	}
//	return 1;
//}
//









int InsMath::Boundingbox_EllipticalAnnulusSection(InsEllipticalAnnulusSection InputEllipticalArc, InsRectangle& boundingbox) {
	start = static_cast<double>(cv::getTickCount());



	//[0]
	boundingbox.x = -1;
	boundingbox.y = -1;
	boundingbox.width = -1;
	boundingbox.height = -1;



	//测试代码:绘制椭圆环
	double x_ = InputEllipticalArc.x;
	double y_ = InputEllipticalArc.y;
	double radiusinsidel_, radiusoutsidel_;
	double radiusinsides_, radiusoutsides_;
	if (InputEllipticalArc.radiusspan > 1) {
		radiusoutsidel_ = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
		radiusinsidel_ = InputEllipticalArc.radiusl;
		//
		radiusoutsides_ = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
		radiusinsides_ = InputEllipticalArc.radiuss;
	}
	else {
		radiusoutsidel_ = InputEllipticalArc.radiusl;
		radiusinsidel_ = InputEllipticalArc.radiusl*InputEllipticalArc.radiusspan;
		//
		radiusoutsides_ = InputEllipticalArc.radiuss;
		radiusinsides_ = InputEllipticalArc.radiuss*InputEllipticalArc.radiusspan;
	}
	double anglestart_ = RAD2DEG(InputEllipticalArc.angleStart);
	double angleSpan_ = RAD2DEG(InputEllipticalArc.angleSpan);
	if (abs(angleSpan_) < 1 && abs(angleSpan_) > 0.01) {
		if (angleSpan_ > 0) {
			angleSpan_ = 1;
		}
		else {
			angleSpan_ = -1;
		}
	}
	double angleend_ = anglestart_ + angleSpan_;


	//
	vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(cv::Point2f(x_,y_), cv::Size2f(radiusoutsidel_ * 2, radiusoutsides_ * 2), RAD2DEG(InputEllipticalArc.angle)));
	double Minx, Miny, Maxx, Maxy;
	Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
	Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
	Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
	Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });



	//
	int height = Maxy - Miny + 1;
	int width = Maxx - Minx + 1;
	cv::Mat imagedisp = cv::Mat::zeros(height, width, CV_8UC1);
	cv::ellipse(imagedisp, cv::Point2d(x_ - Minx, y_ - Miny), cv::Size(radiusoutsidel_, radiusoutsides_),
		RAD2DEG(InputEllipticalArc.angle), anglestart_, angleend_, 1, cv::FILLED, cv::LINE_8);
	cv::ellipse(imagedisp, cv::Point2d(x_ - Minx, y_ - Miny), cv::Size(radiusinsidel_, radiusinsides_),
		RAD2DEG(InputEllipticalArc.angle), 0, 360, 0, cv::FILLED, cv::LINE_8);

	cv::Rect r = cv::boundingRect(imagedisp);


	//DrawRectangle_gray(imagedisp, cv::RotatedRect(cv::Point2f(r.x + r.width / 2, r.y + r.height / 2), cv::Size2f(r.width, r.height), 0), 5, 1);


	r.x += Minx;
	r.y += Miny;
	boundingbox = InsRectangle(r);


	

	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	return true;
}










//计算圆上指定角度的点的坐标
void InsMath::getpointoncircle(InsCircle circle, double angle, cv::Point2d& pointresult) {
	int temp;
	double x0, y0, x1, y1;
	//
	this->IntersectLineCircle(InsLine(circle.center, angle), circle, temp, x0, y0, x1, y1);
	if (this->normalizeAngle(angle) < 0) {
		if (y0 < y1) {
			pointresult.x = x0;
			pointresult.y = y0;
		}
		else if (y0 > y1) {
			pointresult.x = x1;
			pointresult.y = y1;
		}
		else if (y0 == y1) {
			if (this->normalizeAngle(angle) > -halfPI && this->normalizeAngle(angle) <= halfPI) {
				if (x0 < x1) {
					pointresult.x = x0;
					pointresult.y = y0;
				}
				else {
					pointresult.x = x1;
					pointresult.y = y1;
				}
			}
			else {
				if (x0 < x1) {
					pointresult.x = x1;
					pointresult.y = y1;
				}
				else {
					pointresult.x = x0;
					pointresult.y = y0;
				}
			}
		}
	}
	else {
		if (y0 > y1) {
			pointresult.x = x0;
			pointresult.y = y0;
		}
		else if (y0 < y1) {
			pointresult.x = x1;
			pointresult.y = y1;
		}
		else if (y0 == y1) {
			if (this->normalizeAngle(angle) > -halfPI && this->normalizeAngle(angle) <= halfPI) {
				if (x0 < x1) {
					pointresult.x = x0;
					pointresult.y = y0;
				}
				else {
					pointresult.x = x1;
					pointresult.y = y1;
				}
			}
			else {
				if (x0 < x1) {
					pointresult.x = x1;
					pointresult.y = y1;
				}
				else {
					pointresult.x = x0;
					pointresult.y = y0;
				}
			}
		}
	}
}






///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// 已知弧长、两个端点距离，获得新圆弧半径和内角
void  InsMath::optimizeArc1(double arcLength, double distance, double& newRadius, double& newAngle) {
	//最小可能的半径：
	double radiusmin = arcLength / 6.28318;


	// 【2】初始化新的圆弧
	//计算内角不变下的新圆弧
	newAngle = PI;
	//初始值:弧长的差值
	double smallest = abs(arcLength - distance * newAngle / (2 * sin(0.5*newAngle)));


	//【开始迭代】
	double rotStep = PI;
	double tolerance = 0.00001; // 精度
	double delta = MaxDouble; // 迭代值变化量
	double aNew = newAngle;
	//
	int maxiter = 100000;
	int itercount = 0;
	//
	while (delta > tolerance) {
		//
		if (itercount > maxiter) {
			break;
		}
		itercount++;
		//
		if (rotStep == 0) {
			break;
		}
		//
		double aL = aNew;
		double aR = aNew;
		//
		double fL = MaxDouble;
		double fR = MaxDouble;
		while (abs(fL) >= abs(smallest))
		{
			aL = aL - rotStep;
			//
			double temp = sin(0.5*aL);
			fL = abs(arcLength - distance * aL / (2 * temp));
			//
			if (fL < smallest)
			{
				smallest = fL;
				aNew = aL;
			}
			if (fL >= smallest) {
				break;
			}
		}
		while (abs(fR) >= abs(smallest))
		{
			aR = aR + rotStep;
			double temp = sin(0.5*aR);
			fR = abs(arcLength - distance * aR / (2 * temp));

			if (fR < smallest)
			{
				smallest = fR;
				aNew = aR;
			}
			if (fR >= smallest)
				break;
		}
		//
		rotStep = rotStep / 2.0000000000;
		delta = max(rotStep, smallest);
	}

	//
	newAngle = aNew;
	newRadius = distance / 2 / sin(0.5*newAngle);
}



//已知两端点、内角、原始中心，计算新的圆弧信息
void InsMath::countnewarc(double directionorin, cv::Point2d orinCenter,
	cv::Point2d Pointnotmove, cv::Point2d Pointmove_orin, cv::Point2d Pointmove_new,
	cv::Point2d newPoint1, cv::Point2d newPoint2, double angle,double originalThetaextend,
	cv::Point2d& newCenter, double& newRadius) {
	//
	cv::Point2d  middle = (Pointnotmove + Pointmove_new) / 2;
	double anglemiddle = this->AnglePointPoint(newPoint1.x, newPoint1.y, newPoint2.x, newPoint2.y) + directionorin;
	double dist = this->distancepointpoint(Pointnotmove, Pointmove_new) / 2 / tan(angle / 2);
	//

	if (abs(originalThetaextend)>PI) {
		newCenter.x = middle.x - dist * cos(anglemiddle);
		newCenter.y = middle.y - dist * sin(anglemiddle);
	}
	else {
		newCenter.x = middle.x + dist * cos(anglemiddle);
		newCenter.y = middle.y + dist * sin(anglemiddle);
	}
	//初始半径
	newRadius = this->distancepointpoint(Pointnotmove, newCenter);
}




void InsMath::GetNewArcToDisplay(InsCircle originalcircle, double originalTheta1, double originalThetaextend,
	InsCircle lastcircle, double  lastTheta1, double  lastThetaextend,
	cv::Point2d newPoint1, cv::Point2d newPoint2,
	InsCircle& newcircle, double& newTheta1, double& newThetaextend) {

	//【1】 原始圆心、半径和内角
	cv::Point2d originalCenter = originalcircle.center;
	double originalRadius = originalcircle.radius;
	double originalTheta2 = originalTheta1 + originalThetaextend;

	//上一次运行结果圆心、半径和内角
	cv::Point2d lastCenter = lastcircle.center;
	double lastRadius = lastcircle.radius;
	double lastTheta2 = lastTheta1 + lastThetaextend;


	//【2】计算原始起始点和终止点
	cv::Point2d originalPoint1;
	cv::Point2d originalPoint2;
	getpointoncircle(InsCircle(originalCenter, originalRadius), originalTheta1, originalPoint1);
	getpointoncircle(InsCircle(originalCenter, originalRadius), originalTheta2, originalPoint2);
	//判断哪个是起点，哪个是终点，哪个是变化的点，哪个是不变的点
	cv::Point2d Pointnotmove;
	cv::Point2d Pointmove_orin;
	cv::Point2d Pointmove_new;
	//
	vector<double> distance1 = { this->distancepointpoint(newPoint1, originalPoint1),
					  this->distancepointpoint(newPoint1, originalPoint2) ,
					  this->distancepointpoint(newPoint2, originalPoint1),
					  this->distancepointpoint(newPoint2, originalPoint2)
	};
	int minindex = min_element(distance1.begin(), distance1.end()) - distance1.begin();
	//
	if (minindex == 0) {
		//newPoint1和originalPoint1配对
		Pointnotmove = newPoint1;
		Pointmove_orin = originalPoint2;
		Pointmove_new = newPoint2;
		//
		newPoint1 = newPoint1;
		newPoint2 = newPoint2;
	}
	else if (minindex == 1) {
		//newPoint1和originalPoint2配对
		Pointnotmove = newPoint1;
		Pointmove_orin = originalPoint1;
		Pointmove_new = newPoint2;
		//
		cv::Point2d temp = newPoint1;
		newPoint1 = newPoint2;
		newPoint2 = temp;
	}
	else if (minindex == 2) {
		//newPoint2和originalPoint1配对
		Pointnotmove = newPoint2;
		Pointmove_orin = originalPoint2;
		Pointmove_new = newPoint1;
		//
		cv::Point2d temp = newPoint1;
		newPoint1 = newPoint2;
		newPoint2 = temp;
	}
	else {
		//newPoint2和originalPoint2配对
		Pointnotmove = newPoint2;
		Pointmove_orin = originalPoint1;
		Pointmove_new = newPoint1;
		//
		newPoint1 = newPoint1;
		newPoint2 = newPoint2;
	}



	//【3】
	cv::Point2d  middleorin = (Pointnotmove + Pointmove_orin) / 2;
	//
	double directionorin;
	//directionorin = this->AnglePointPoint(middleorin.x, middleorin.y, originalCenter.x, originalCenter.y) -
	//	this->AnglePointPoint(Pointnotmove.x, Pointnotmove.y, Pointmove_orin.x, Pointmove_orin.y);
	if (originalThetaextend <= -PI) {
		directionorin = halfPI;
	}
	else if (originalThetaextend > -PI && originalThetaextend <= 0) {
		directionorin = -halfPI;
	}
	else if (originalThetaextend > 0 && originalThetaextend <= PI) {
		directionorin = halfPI;
	}
	else if (originalThetaextend > PI) {
		directionorin = -halfPI;
	}
	


	//【4】
	double distanceorin = this->distancepointpoint(Pointnotmove.x, Pointnotmove.y, Pointmove_orin.x, Pointmove_orin.y);
	double distancenew = this->distancepointpoint(Pointnotmove.x, Pointnotmove.y, Pointmove_new.x, Pointmove_new.y);
	//
	double ArcLengthorin = originalRadius * min(max(abs(originalThetaextend),0.0),twoPI);
	//
	cv::Point2d newCenter;
	double newRadius;
	double newAngle;
	//
	if (distancenew <= ArcLengthorin) {
		//【1】弧长等于ArcLengthorin
		//已知弧长和距离，计算新的半径和内角
		optimizeArc1(ArcLengthorin, distancenew, newRadius, newAngle);
		//计算新的中心点
		this->countnewarc(directionorin, originalCenter, Pointnotmove, Pointmove_orin, Pointmove_new, newPoint1,  newPoint2, newAngle, originalThetaextend,
			newCenter, newRadius);
	}
	else {
		//【2】弧长大于ArcLengthorin
		//迭代计算一个合适的圆弧使弧长的变化最小
		double ArcLengthnew = distancenew*1.05;
		//
		optimizeArc1(ArcLengthnew, distancenew, newRadius, newAngle);
		this->countnewarc(directionorin, originalCenter, Pointnotmove, Pointmove_orin, Pointmove_new, newPoint1, newPoint2, newAngle, originalThetaextend,
			newCenter, newRadius);
	}



	newTheta1 = this->AnglePointPoint(newCenter.x, newCenter.y, newPoint1.x, newPoint1.y); // 起始角度
	newcircle.center = newCenter;
	newcircle.radius = newRadius;


	//
	double newTheta2 = this->AnglePointPoint(newCenter.x, newCenter.y, newPoint2.x, newPoint2.y); // 结束角度
	double extend0 = newTheta2 - PI * 2 - newTheta1;
	double extend1 = newTheta2 - newTheta1;
	double extend2 = newTheta2 + PI * 2 - newTheta1;
	vector<double> subs = { abs(extend0 - lastThetaextend),abs(extend1 - lastThetaextend),abs(extend2 - lastThetaextend) };
	int minsubindex = min_element(subs.begin(), subs.end()) - subs.begin();
	if (minsubindex == 0) {
		newThetaextend = extend0;
	}
	else if (minsubindex == 1) {
		newThetaextend = extend1;
	}
	else if (minsubindex == 2) {
		newThetaextend = extend2;
	}





}