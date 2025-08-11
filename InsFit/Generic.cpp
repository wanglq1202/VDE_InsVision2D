#include"pch.h"
#include"Generic.h"

void DrawArrow(cv::Mat& inputMat, cv::Point2d p1, cv::Point2d p2, int dSize, cv::Scalar color, int nThickness = 1)
{
	if (inputMat.empty())
	{
		return;
	}
	double dK = ((double)p2.y - (double)p1.y) / ((double)p2.x - (double)p1.x);
	double dAngle = atan(dK) * 180 / PI;
	line(inputMat, p1, p2, color, nThickness, cv::LINE_AA);
	cv::RotatedRect rotateRect(p2, cv::Size(dSize, dSize * 0.5), dAngle);
	//Point2f rectPoints[4];
	//rotateRect.vpdEquinoxPoints(rectPoints);
	vector<cv::Point2f>rectPoints = points_RotatedRect(rotateRect);


	if ((dAngle >= 0 && p1.x <= p2.x) || (dAngle < 0 && p1.x <= p2.x))
	{
		line(inputMat, p2, rectPoints[0], color, nThickness, cv::LINE_AA);
		line(inputMat, p2, rectPoints[1], color, nThickness, cv::LINE_AA);
	}
	else
	{
		line(inputMat, p2, rectPoints[2], color, nThickness, cv::LINE_AA);
		line(inputMat, p2, rectPoints[3], color, nThickness, cv::LINE_AA);
	}
}


double GetPPDistance(cv::Point2d p1, cv::Point2d p2)
{
	return sqrt(pow((p1.x - p2.x), 2) + pow((p1.y - p2.y), 2));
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