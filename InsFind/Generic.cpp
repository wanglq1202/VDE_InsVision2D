#include"pch.h"
#include"Generic.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
//


double GetPPDistance(cv::Point2d p1, cv::Point2d p2)
{
	return sqrt(pow((p1.x - p2.x), 2) + pow((p1.y - p2.y), 2));
}

//[12]计算点到直线的垂足坐标
cv::Point2d findfoot(InsLine line, cv::Point2d p)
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
		float A2 = k * k;
		//
		pFoot.x = (p.x + A * p.y - A * C) / (A2 + 1);
		pFoot.y = (A2 * p.y + A * p.x + C) / (A2 + 1);
	}
	return pFoot;
}


double  distancepointpoint(double startX, double startY, double endX, double endY) {
	return sqrt((startY - endY)*(startY - endY) + (startX - endX)*(startX - endX));
}


double GetPLDistance(double x, double y, InsLine line) {
	//计算点到直线的垂足
	cv::Point2d pointfoot = findfoot(line, cv::Point2d(x, y));
	//计算垂足到point的距离
	return distancepointpoint(pointfoot.x, pointfoot.y, x, y);
}

vector<double>  binaryEquationGetKB(double x1, double y1, double x2, double y2) {
	double k = (y1 - y2) / (x1 - x2);
	double b = (x1 * y2 - x2 * y1) / (x1 - x2);
	return{ k,b };
}


vector<double>  quadEquationGetX(double a, double  b, double  c) {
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



bool  intersectlinecircle(InsLine line, InsCircle circle, vector<cv::Point2d>& pointsintersection) {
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
			double d = sqrt(pow(circle.radius, 2) - pow(line.start.x - circle.center.x, 2));
			pointsintersection.emplace_back(line.start.x, circle.center.y - d);
			pointsintersection.emplace_back(line.start.x, circle.center.y + d);
			return true;
		}
	}
	return false;
}



int  IntersectLineCircle(InsLine line, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	//
	vector<cv::Point2d> pointsintersection;
	bool flag = intersectlinecircle(line, circle, pointsintersection);
	//
	if (pointsintersection.size() == 1) {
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

bool onsegment(cv::Point2d Q, InsLineSegment L)
{

	//【新实现】
	double temp = abs(GetPPDistance(Q, L.start) + GetPPDistance(Q, L.end) - GetPPDistance(L.end, L.start));
	if (temp < 1e-4) {
		return true;
	}
	else {
		return false;
	}

}


int  IntersectSegmentCircle(InsLineSegment segment, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = 0;
	y0 = 0;
	x1 = 0;
	y1 = 0;
	//
	int numpoints_t;
	double x0_t, y0_t, x1_t, y1_t;
	int flag =  IntersectLineCircle(InsLine(segment.start, segment.end), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
	//
	if (flag == 0) {
		//所在直线与圆不相交
		numpoints_t = 0;
		return 0;
	}
	if (flag != 0 && numpoints_t == 1) {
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


double GetPCDistance(double x, double y, InsCircle circle) {
	double circleX = 0;
	double circleY = 0;
	//判断点与圆的关系
	double dist = distancepointpoint(x, y, circle.center.x, circle.center.y);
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
		IntersectSegmentCircle(InsLineSegment(circle.center, cv::Point2d(x, y)), circle, numpoints_t, x0_t, y0_t, x1_t, y1_t);
		if (numpoints_t > 0) {
			circleX = x0_t;
			circleY = y0_t;
		}
		return dist - circle.radius;
	}
	return 0;
}



cv::Point2d GetPPCenter(cv::Point2d p1, cv::Point2d p2)
{
	return cv::Point2d((p1.x + p2.x) * 0.5, (p1.y + p2.y) * 0.5);
}

double GetLineSlope(cv::Point2d p1, cv::Point2d p2)
{
	return (p1.y - p2.y) / (p1.x - p2.x);
}

void GetEquinoxPointsOfLine(cv::Point2d pdStart, cv::Point2d pdEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints)
{
	if (nEquinoxNums == 0)
	{
		return;
	}
	vpdEquinoxPoints.clear();
	double dXoffset = (pdEnd.x - pdStart.x) / nEquinoxNums;
	double dYoffset = (pdEnd.y - pdStart.y) / nEquinoxNums;
	for (int i = 0; i < nEquinoxNums - 1; i++)
	{
		double dx = dXoffset * ((double)i + 1);
		double dy = dYoffset * ((double)i + 1);
		vpdEquinoxPoints.push_back(cv::Point2d(pdStart.x + dx, pdStart.y + dy));
	}
}

/// <summary>
/// Get the endpoints of a line via the line's center point, length and angle with x-axis
/// </summary>
/// <param name="pdCenter">line's center</param>
/// <param name="dAngle">the angle between the line and the X axis. The unit is the degree</param>
/// <param name="dLength">line's length</param>
/// <param name="vpdEndPoints">line's endpoints, 1st element is the start end point.</param>
void GetEndPointsOfLine(cv::Point2d pdCenter, double dAngle, double dLength, cv::Point2d& pdStart, cv::Point2d& pdEnd)
{
	pdStart.x = pdCenter.x - cos(-dAngle) * 0.5 * dLength;
	pdStart.y = pdCenter.y - sin(-dAngle) * 0.5 * dLength;
	pdEnd = cv::Point2d(pdCenter.x * 2 - pdStart.x, pdCenter.y * 2 - pdStart.y);

}



/// <summary>
///  Calculate the angle between a vector with x-axis. Formula: cosΘ=vector.x^2/(√(vector.x^2+vector.y^2)+vector.x)
/// </summary>
/// <param name="p1">the start point of the vector</param>
/// <param name="p2">the end point of the vector</param>
/// <returns>degree</returns>
double GetAngleVecWithX(cv::Point2d p1, cv::Point2d p2)
{
	if (p1 == p2)
	{
		return -1;
	}
	cv::Point2d vector = p2 - p1;
	if (vector.x == 0)
	{
		if (vector.y > 0)
		{
			return PI/2;
		}
		else
		{
			return -PI / 2;
		}
	}
	double angle = acos(pow(vector.x, 2) / (vector.x * sqrt(pow(vector.x, 2) + pow(vector.y, 2))));
	if (p1.y > p2.y)
	{
		angle = -angle;
	}


	return  angle;
}

double GetPointToLineDistance(cv::Point2d p1, double dK, double dB)
{
	return abs(dK * p1.x - p1.y + dB) / sqrt(1 + dK * dK);
}

cv::Point2d GetIntersectionOfLines(cv::Point2d p1, cv::Point2d p2, cv::Point2d p11, cv::Point2d p22)
{
	double dK1 = (p1.y - p2.y) / (p1.x - p2.x);
	double dK2 = (p11.y - p22.y) / (p11.x - p22.x);

	if (dK1 == dK2)//parallel
	{
		return cv::Point2d(-1, -1);
	}
	cv::Point2d pdIntersection(0, 0);
	if (isinf(dK1) || isnan(dK1))//paralle to the y-axis
	{
		pdIntersection.x = p1.x;
		double dB2 = p11.y - dK2 * p11.x;
		pdIntersection.y = dK2 * pdIntersection.x + dB2;
	}
	else if (isinf(dK2) || isnan(dK2))
	{
		pdIntersection.x = p11.x;
		double dB1 = p1.y - dK1 * p1.x;
		pdIntersection.y = dK1 * pdIntersection.x + dB1;
	}
	else
	{
		double dB1 = p1.y - dK1 * p1.x;
		double dB2 = p11.y - dK2 * p11.x;
		pdIntersection.x = (dB2 - dB1) / (dK1 - dK2);
		pdIntersection.y = dK1 * pdIntersection.x + dB1;
	}
	return pdIntersection;
}

void GetEquinoxPointsOfCircle(cv::Point2d pdCenter, double dRadius, double d_angleStart, double d_angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints)
{
	if (nEquinoxNums == 0)
	{
		return;
	}
	double dEquinoxAngle = (d_angleEnd- d_angleStart) / nEquinoxNums;
	cv::Point2d p1, p2;
	double dAngle = 0;
	vpdEquinoxPoints.clear();

	for (int i = 0; i < nEquinoxNums; i++)
	{
		//传入弧度
		GetEndPointsOfLine(pdCenter, dAngle, 2 * dRadius, p1, p2);
		vpdEquinoxPoints.push_back(p2);
		dAngle += dEquinoxAngle;
	}
}



void GetEquinoxPointsOfEllipse(cv::RotatedRect ellipse, double angleStart, double angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints) {
	if (nEquinoxNums == 0){
		return;
	}
	vpdEquinoxPoints.clear();
	//【1】方法1
	vector<cv::Point2f> point = points_RotatedRect(ellipse);
	//Point2f point[4];
	//ellipse.points(point);
	int width = point[FindMaxIndex(vector<double>{ point[0].x, point[1].x, point[2].x, point[3].x })].x + 2;
	int height = point[FindMaxIndex(vector<double>{ point[0].y, point[1].y, point[2].y, point[3].y })].y + 2;
	cv::Mat image = cv::Mat::zeros(cv::Size(width, height), CV_8UC1);
	cv::ellipse(image, ellipse, 255, cv::FILLED);
	//
	vector < vector<cv::Point>> Contours;
	findContours(image, Contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());
	vector<cv::Point> ellipsePoints = Contours[0];
	//vector<double> angles;
	//
	vector<cv::Point> pointsRect;
	pointsRect.push_back(cv::Point((point[0].x+point[1].x)/2, (point[0].y + point[1].y) / 2));
	pointsRect.push_back(cv::Point((point[1].x + point[2].x) / 2, (point[1].y + point[2].y) / 2));
	pointsRect.push_back(cv::Point((point[2].x + point[3].x) / 2, (point[2].y + point[3].y) / 2));
	pointsRect.push_back(cv::Point((point[3].x + point[0].x) / 2, (point[3].y + point[0].y) / 2));
	



	int stride = max(int(ellipsePoints.size() / nEquinoxNums), 1);
	for (int i = 0; i < ellipsePoints.size(); i+=1 ) {   
		if (i%stride ==0) {
			vpdEquinoxPoints.push_back(ellipsePoints[i]);
		}

		//【想法3】
		if (min_distance(ellipsePoints[i], pointsRect) < 3) {
			if (i>3 && i< ellipsePoints.size()-4) {
				vpdEquinoxPoints.push_back(ellipsePoints[i - 1]);
				vpdEquinoxPoints.push_back(ellipsePoints[i + 1]);
			}
		}
	}

}



void GetEquinoxPointsOfEllipse(InsRectangleAffine ellipse, double angleStart, double angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints) {
	if (nEquinoxNums == 0) {
		return;
	}
	vpdEquinoxPoints.clear();
	//【1】方法1
	vector<cv::Point2f> point = points_InsRectangleAffine(ellipse);
	//Point2f point[4];
	//ellipse.points(point);
	int width = point[FindMaxIndex(vector<double>{ point[0].x, point[1].x, point[2].x, point[3].x })].x + 2;
	int height = point[FindMaxIndex(vector<double>{ point[0].y, point[1].y, point[2].y, point[3].y })].y + 2;
	cv::Mat image = cv::Mat::zeros(cv::Size(width, height), CV_8UC1);
	cv::ellipse(image, byRectangleAffinedIns(ellipse), 255, cv::FILLED);
	//
	vector < vector<cv::Point>> Contours;
	findContours(image, Contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());
	vector<cv::Point> ellipsePoints = Contours[0];
	//vector<double> angles;
	//
	vector<cv::Point> pointsRect;
	pointsRect.push_back(cv::Point((point[0].x + point[1].x) / 2, (point[0].y + point[1].y) / 2));
	pointsRect.push_back(cv::Point((point[1].x + point[2].x) / 2, (point[1].y + point[2].y) / 2));
	pointsRect.push_back(cv::Point((point[2].x + point[3].x) / 2, (point[2].y + point[3].y) / 2));
	pointsRect.push_back(cv::Point((point[3].x + point[0].x) / 2, (point[3].y + point[0].y) / 2));




	int stride = max(int(ellipsePoints.size() / nEquinoxNums), 1);
	for (int i = 0; i < ellipsePoints.size(); i += 1) {
		if (i%stride == 0) {
			vpdEquinoxPoints.push_back(ellipsePoints[i]);
		}

		//【想法3】
		if (min_distance(ellipsePoints[i], pointsRect) < 3) {
			if (i > 3 && i < ellipsePoints.size() - 4) {
				vpdEquinoxPoints.push_back(ellipsePoints[i - 1]);
				vpdEquinoxPoints.push_back(ellipsePoints[i + 1]);
			}
		}
	}

}






void GetEquinoxPointsOfPoints(vector<cv::Point> points, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints) {
	vpdEquinoxPoints.clear();
	//
	//
	for (int i = 0; i < points.size(); i += points.size() / nEquinoxNums)
	{
		vpdEquinoxPoints.push_back(points[i]);
	}
}







int FindMaxIndex(vector<int> Tuple) {
	vector<int>::iterator itMax = max_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMax);
}


int FindMaxIndex(vector<double> Tuple) {
	vector<double>::iterator itMax = max_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMax);
}

int FindABSMaxIndex(vector<double> Tuple) {
	if (Tuple.size()==0) {
		return -1;
	}
	//
	double Max = abs(Tuple[0]);
	int MaxIndex = 0;
	for (int i = 0; i < Tuple.size();i++) {
		if (abs(Tuple[i])> Max) {
			Max = abs(Tuple[i]);
			MaxIndex = i;
		}
	}
	return MaxIndex;
}


int FindMaxIndex(vector<float> Tuple) {
	vector<float>::iterator itMax = max_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMax);
}

int FindMinIndex(vector<int> Tuple) {
	vector<int>::iterator itMin = min_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMin);
}


int FindMinIndex(vector<double> Tuple) {
	vector<double>::iterator itMin = min_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMin);
}

int FindMinIndex(vector<float> Tuple) {
	vector<float>::iterator itMin = min_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMin);
}


double min_distance(cv::Point point,vector<cv::Point> points) {
	double distance_Min = INT_MAX;
	for (int i = 0; i < points.size();i++) {
		if (sqrt((point.x- points[i].x)*(point.x - points[i].x) + (point.y - points[i].y)*(point.y - points[i].y))< distance_Min) {
			distance_Min = sqrt((point.x - points[i].x)*(point.x - points[i].x) + (point.y - points[i].y)*(point.y - points[i].y));
		}
	}
	return distance_Min;
}


double min_distance(cv::Point2d point, vector<cv::Point2d> points) {
	double distance_Min = INT_MAX;
	for (int i = 0; i < points.size(); i++) {
		if (sqrt((point.x - points[i].x)*(point.x - points[i].x) + (point.y - points[i].y)*(point.y - points[i].y)) < distance_Min) {
			distance_Min = sqrt((point.x - points[i].x)*(point.x - points[i].x) + (point.y - points[i].y)*(point.y - points[i].y));
		}
	}
	return distance_Min;
}







void GetCoordinationXY(double rad, double& x, double& y)
{
	x = 0;
	y = 0;


	rad = normalizeAngle(rad);

	if (rad > -PI - Accurateness1 && rad < -PI / 2)
	{
		x = -cos(rad + PI);
		y = -sin(rad + PI);
	}
	else if (rad > -PI / 2 - Accurateness1 && rad < 0)
	{
		x = cos(-rad);
		y = -sin(-rad);
	}
	else if (rad > 0 - Accurateness1 && rad < PI / 2)
	{
		x = cos(rad);
		y = sin(rad);
	}
	else if (rad > PI / 2 - Accurateness1 && rad < PI + Accurateness1)
	{
		x = -cos(PI - rad);
		y = sin(PI - rad);
	}
}

void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, double  matrixtransform00, double  matrixtransform01, double  matrixtransform10, double matrixtransform11,
	double translationX, double translationY) {
	outputPointx = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
	outputPointy = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
}

double MapAngle(double inputRad, double  matrixtransform00, double  matrixtransform01, double  matrixtransform10, double matrixtransform11,
	double translationX, double translationY) {
	double outputRad;
	//
	double x0 = 0, y0 = 0;
	double x1, y1;
	GetCoordinationXY(inputRad, x1, y1);
	//
	double Out0x, Out0y, Out1x, Out1y;
	MapPoint(x0, y0, Out0x, Out0y,   matrixtransform00,   matrixtransform01,   matrixtransform10,  matrixtransform11,
		 translationX,  translationY);
	MapPoint(x1, y1, Out1x, Out1y, matrixtransform00, matrixtransform01, matrixtransform10, matrixtransform11,
		translationX, translationY);


	// 归一化到 [-π, π]
	outputRad = std::atan2(Out1y - Out0y, Out1x - Out0x);
	outputRad = normalizeAngle(outputRad);
	// 调整到输入角度的周期
	double diff = outputRad - inputRad;
	diff = std::fmod(diff, twoPI);
	if (diff > PI) {
		outputRad -= twoPI;
	}
	else if (diff < -PI) {
		outputRad += twoPI;
	}
	return outputRad;
}

