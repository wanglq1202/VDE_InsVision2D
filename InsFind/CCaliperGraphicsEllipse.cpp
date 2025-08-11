#include"pch.h"
#include "CCaliperGraphicsEllipse.h"
#include "Generic.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
//
//


CCaliperGraphicsEllipse::CCaliperGraphicsEllipse()
{
	m_pdCenter = cv::Point2d(0, 0);
	m_dRadius = 0;
	m_dMeasureLength = 0;
	m_dMeasureHeight = 0;
	m_dSigma = 1;
	m_nThreshold = 30;
	m_nTranslation = 1;
	m_nMeasureNums = 0;
	m_pdSampleLineEnd = cv::Point2d(0, 0);
	m_nSampleDirecion = 0;
	m_dthresholdFitting = 10;
	m_nMaxiterations = 2500;
	ransacfitting.m_dthresholdFitting = m_dthresholdFitting;
	ransacfitting.m_nMaxiterations = m_nMaxiterations;
}


CCaliperGraphicsEllipse::CCaliperGraphicsEllipse(double thresholdFitting,int Maxiterations)
{
	m_pdCenter = cv::Point2d(0, 0);
	m_dRadius = 0;
	m_dMeasureLength = 0;
	m_dMeasureHeight = 0;
	m_dSigma = 1;
	m_nThreshold = 30;
	m_nTranslation = 1;
	m_nMeasureNums = 0;
	m_pdSampleLineEnd = cv::Point2d(0, 0);
	m_nSampleDirecion = 0;
	m_dthresholdFitting = thresholdFitting;
	m_nMaxiterations = Maxiterations;
	ransacfitting.m_dthresholdFitting = m_dthresholdFitting;
	ransacfitting.m_nMaxiterations = m_nMaxiterations;
}



bool CCaliperGraphicsEllipse::IsPointInEllipse(InsEllipse ellipse, cv::Point2d pdPoint)
{
	//
	vector<cv::Point2f> point = points_InsRectangleAffine(ellipse.rectangle);
	//Point2f point[4];
	//ellipse.rectangle.vpdEquinoxPoints(point);
	//vector<cv::Point> points = ellipse.rectangle.points;
	int width = point[FindMaxIndex(vector<double>{ point[0].x, point[1].x , point[2].x , point[3].x })].x + 2;
	int height = point[FindMaxIndex(vector<double>{ point[0].y, point[1].y , point[2].y , point[3].y })].y + 2;
	cv::Mat image = cv::Mat::zeros(cv::Size(width,height),CV_8UC1);
	cv::ellipse(image, byRectangleAffinedIns(ellipse.rectangle),255, cv::FILLED);
	if (image.at<unsigned char>(pdPoint)>0) {
		return true;
	}
	return false;
}


void CCaliperGraphicsEllipse::CreateCaliper(cv::Mat& InputMat, cv::RotatedRect ellepseInit, double angleStart, double angleEnd, double dMeasureLength, double dMeasureHeight,
	double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection)
{
	if (InputMat.empty())
	{
		return;
	}
	InputMat.copyTo(m_mInputMat);
	m_pdCenter = ellepseInit.center;
	m_dMeasureLength = dMeasureLength;
	m_dMeasureHeight = dMeasureHeight;
	m_dSigma = dSigma;
	m_nThreshold = nThreshold;
	m_nTranslation = nTranslation;
	m_nMeasureNums = nMesureNums;
	m_nSampleDirecion = nSampleDirection;
	//绘制初始椭圆
	//cv::ellipse(InputMat, ellepseInit,  Cyan);
	//circle(InputMat, pdCenter, dRadius, Cyan);
	//绘制平分点
	GetEquinoxPointsOfEllipse(ellepseInit,  angleStart,  angleEnd, m_nMeasureNums, m_vpdEquinoxPoints);
	cv::RotatedRect rRect;
	double dAngle = 0;
	m_vdMeasureAngle.clear();
	cv::Point2d pdStart, pdEnd;
	//保存卡尺
	Calipers.clear();
	for (int i = 0; i < m_vpdEquinoxPoints.size(); i++)
	{
		if (m_nSampleDirecion == 1)
		{
			dAngle = GetAngleVecWithX(ellepseInit.center, m_vpdEquinoxPoints[i]);
		}
		else if (m_nSampleDirecion == 0)
		{
			dAngle = GetAngleVecWithX(m_vpdEquinoxPoints[i], ellepseInit.center);
		}
		GetEndPointsOfLine(m_vpdEquinoxPoints[i], dAngle, m_dMeasureLength, pdStart, pdEnd);
		//DrawArrow(InputMat, pdStart, pdEnd, m_dMeasureLength, Cyan,1);
		m_vdMeasureAngle.push_back(dAngle);
		rRect = cv::RotatedRect(m_vpdEquinoxPoints[i], cv::Size2f(dMeasureLength, dMeasureHeight), dAngle);
		Calipers.push_back(rRect);
		//DrawRectangle(InputMat, rRect, Blue, 1);
	}

	//Draws the sampling line direction
	dAngle = m_nSampleDirecion == 1 ? 0 : 180;
	int nIndex = 0;
	GetEndPointsOfLine(m_vpdEquinoxPoints[nIndex], dAngle, dMeasureLength, pdStart, m_pdSampleLineEnd);
	m_pdSampleLineCenter = m_vpdEquinoxPoints[nIndex];
	//DrawArrow(InputMat, pdStart, m_pdSampleLineEnd, m_dMeasureLength, Cyan,1);
	//circle(InputMat, m_pdSampleLineEnd, m_nCircleSize, Red, 1, 16);
}


void CCaliperGraphicsEllipse::CreateCaliper(cv::Mat& InputMat, InsRectangleAffine ellepseInit, double angleStart, double angleEnd, double dMeasureLength, double dMeasureHeight,
	double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection)
{
	if (InputMat.empty())
	{
		return;
	}
	InputMat.copyTo(m_mInputMat);
	m_pdCenter = ellepseInit.center;
	m_dMeasureLength = dMeasureLength;
	m_dMeasureHeight = dMeasureHeight;
	m_dSigma = dSigma;
	m_nThreshold = nThreshold;
	m_nTranslation = nTranslation;
	m_nMeasureNums = nMesureNums;
	m_nSampleDirecion = nSampleDirection;
	//绘制初始椭圆
	//cv::ellipse(InputMat, ellepseInit,  Cyan);
	//circle(InputMat, pdCenter, dRadius, Cyan);
	//绘制平分点
	GetEquinoxPointsOfEllipse(ellepseInit, angleStart, angleEnd, m_nMeasureNums, m_vpdEquinoxPoints);
	cv::RotatedRect rRect;
	double dAngle = 0;
	m_vdMeasureAngle.clear();
	cv::Point2d pdStart, pdEnd;
	//保存卡尺
	Calipers.clear();
	for (int i = 0; i < m_vpdEquinoxPoints.size(); i++)
	{
		if (m_nSampleDirecion == 1)
		{
			dAngle = GetAngleVecWithX(ellepseInit.center, m_vpdEquinoxPoints[i]);
		}
		else if (m_nSampleDirecion == 0)
		{
			dAngle = GetAngleVecWithX(m_vpdEquinoxPoints[i], ellepseInit.center);
		}
		GetEndPointsOfLine(m_vpdEquinoxPoints[i], dAngle, m_dMeasureLength, pdStart, pdEnd);
		//DrawArrow(InputMat, pdStart, pdEnd, m_dMeasureLength, Cyan,1);
		m_vdMeasureAngle.push_back(dAngle);
		rRect = cv::RotatedRect(m_vpdEquinoxPoints[i], cv::Size2f(dMeasureLength, dMeasureHeight), dAngle);
		Calipers.push_back(rRect);
		//DrawRectangle(InputMat, rRect, Blue, 1);
	}

	//Draws the sampling line direction
	dAngle = m_nSampleDirecion == 1 ? 0 : PI;
	int nIndex = 0;
	GetEndPointsOfLine(m_vpdEquinoxPoints[nIndex], dAngle, dMeasureLength, pdStart, m_pdSampleLineEnd);
	m_pdSampleLineCenter = m_vpdEquinoxPoints[nIndex];
	//DrawArrow(InputMat, pdStart, m_pdSampleLineEnd, m_dMeasureLength, Cyan,1);
	//circle(InputMat, m_pdSampleLineEnd, m_nCircleSize, Red, 1, 16);
}




void CCaliperGraphicsEllipse::FitEllipse(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse) {
	//
	vector<cv::Point> points;
	for (int i = 0; i < pdPoints.size();i++) {
		points.push_back(cv::Point(pdPoints[i].x, pdPoints[i].y));
	}
	if (pdPoints.size()<7) {
		rectEllipse = cv::RotatedRect();
	}
	else {
		rectEllipse = cv::fitEllipse(points);
	}

}


void CCaliperGraphicsEllipse::FitEllipseAMS(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse) {
	//
	vector<cv::Point> points;
	for (int i = 0; i < pdPoints.size(); i++) {
		points.push_back(cv::Point(pdPoints[i].x, pdPoints[i].y));
	}
	if (pdPoints.size() < 7) {
		rectEllipse = cv::RotatedRect();
	}
	else {
		rectEllipse = cv::fitEllipseAMS(points);
	}
}
void CCaliperGraphicsEllipse::FitEllipseDirect(vector<cv::Point2d>& pdPoints, cv::RotatedRect& rectEllipse) {
	//
	vector<cv::Point> points;
	for (int i = 0; i < pdPoints.size(); i++) {
		points.push_back(cv::Point(pdPoints[i].x, pdPoints[i].y));
	}
	if (pdPoints.size() < 7) {
		rectEllipse = cv::RotatedRect();
	}
	else {
		rectEllipse = cv::fitEllipseDirect(points);
	}
}


//
void CCaliperGraphicsEllipse::FitEllipseRansac(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse)
{
	//
	vector<cv::Point> points;
	for (int i = 0; i < pdPoints.size(); i++) {
		points.push_back(cv::Point(pdPoints[i].x, pdPoints[i].y));
	}
	//
	vector<cv::RotatedRect> ellipseresult = ransacfitting.testEllipse2dMulti(points);
	if (ellipseresult.size()>0) {
		rectEllipse = ellipseresult[0];
	}
	else {
		rectEllipse = cv::RotatedRect();
	}
}


bool get_contours_angle(vector<cv::Point> contours, int Sigma, vector<double> &Angles) {
	Angles.clear();
	//
	double Angle;
	cv::Point p1, p2;
	int SigmaSize = Sigma / 2;
	//
	if (contours.size() < Sigma) {
		return false;
	}
	//
	for (int i = 0; i < contours.size(); i++) {
		if (i < SigmaSize) {
			p1 = contours[i + SigmaSize];
			p2 = contours[contours.size() - (SigmaSize - i)];
			Angle = Pai - atan2((p1.y - p2.y), (p1.x - p2.x));
			Angles.push_back(Angle);

		}
		else if (i >= contours.size() - SigmaSize) {
			p1 = contours[i - SigmaSize];
			p2 = contours[SigmaSize + i - contours.size()];
			Angle = Pai - atan2((p1.y - p2.y), (p1.x - p2.x));
			Angles.push_back(Angle);
		}
		else {
			p1 = contours[i - SigmaSize];
			p2 = contours[i + SigmaSize];
			Angle = Pai - atan2((p1.y - p2.y), (p1.x - p2.x));
			Angles.push_back(Angle);
		}
	}
	return true;
}


void CCaliperGraphicsEllipse::EllipseRansacFilter(vector<cv::Point2d>pdPoints,  vector<cv::Point2d>& PointsWithin) {
	//
	vector<cv::Point> points;
	for (int i = 0; i < pdPoints.size(); i++) {
		points.push_back(cv::Point(pdPoints[i].x, pdPoints[i].y));
	}
	//
	vector <vector< cv::Point2d >> pointwiths;
	ransacfitting.testEllipse2dMulti(points, pointwiths);
	PointsWithin.clear();
	if (pointwiths.size()>0) {
		for (int i = 0; i < pointwiths[0].size(); i++) {
			PointsWithin.push_back(cv::Point2d(pointwiths[0][i].x, pointwiths[0][i].y));
		}
	}

}


void CCaliperGraphicsEllipse::generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations) {
	// 如果当前组合数量已经达到最大限制，则直接返回
	if (combinations.size() >= maxCombinations) {
		return;
	}

	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		// 递归生成组合
		generateCombinations_forces(n, m - 1, current, combinations, i + 1, maxCombinations);
		current.pop_back();

		// 检查是否已经达到最大组合数量，如果是，则直接返回
		if (combinations.size() >= maxCombinations) {
			return;
		}
	}
}


void CCaliperGraphicsEllipse::generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start) {
	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		generateCombinations(n, m - 1, current, combinations, i + 1);
		current.pop_back();
	}
}





//当丢失点数大于给进点数时，强制保留五个点拟合一个圆
bool CCaliperGraphicsEllipse::MissingPointsEllipseFilter_ForceSave5Points(const vector<cv::Point2d>& points, InsEllipse& ellipse, int m_nMissingPoints, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	ellipse.Center = cv::Point2d(-1, -1);
	ellipse.RadiusL = -1;
	ellipse.RadiusS = -1;
	ellipse.angle = -1;
	//
	if (pointsnum >= 5) {
		for (int i = 0; i < pointsnum; i++) {
			if (pointsfitting.size() == 5 || pointsfitting.size() == pointsnum - m_nMissingPoints) {
				if (LeastSquareEllipseFilter(pointsfitting, ellipse)) {
					pointsused = pointsfitting;
					return true;
				}
				else {
					return false;
				}
			}
			else {
				//[1]用当前点拟合一个椭圆
				InsEllipse ellipsetemp;
				if (LeastSquareEllipseFilter(pointsfitting, ellipsetemp) == false) {
					continue;
				}
				//[2]计算所有点到这个椭圆的距离
				double distancemax = 0;
				int distancemaxindex = 0;
				for (int j = 0; j < pointsfitting.size(); j++) {
					double temp;
					double distancetemp = DistancePointEllipse(pointsfitting[j].x, pointsfitting[j].y, ellipsetemp,temp ,temp);
					if (distancetemp > distancemax) {
						distancemax = distancetemp;
						distancemaxindex = j;
					}
				}
				//[3]把距离最大的点erase出去生成新的pointsfitting
				pointsfitting.erase(pointsfitting.begin() + distancemaxindex);
			}
		}
	}
	return false;
}


//和vp一样的拟合方式
bool CCaliperGraphicsEllipse::MissingPointsEllipseFilter(const vector<cv::Point2d>& points, InsEllipse& ellipse,int m_nMissingPoints, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	ellipse.Center = cv::Point2d(-1, -1);
	ellipse.RadiusL = -1;
	ellipse.RadiusS = -1;
	ellipse.angle = -1;
	//
	if (pointsnum -m_nMissingPoints >= 5) {
		for (int i = 0; i < pointsnum; i++) {
			if (pointsfitting.size() == pointsnum - m_nMissingPoints) {
				if (LeastSquareEllipseFilter(pointsfitting, ellipse)) {
					pointsused = pointsfitting;
					return true;
				}
				else {
					return false;
				}
			}
			else {
				//[1]用当前点拟合一个圆
				InsEllipse ellipsetemp;
				if (LeastSquareEllipseFilter(pointsfitting, ellipsetemp) == false) {
					continue;
				}
				//[2]计算所有点到这条直线的距离
				double distancemax = 0;
				int distancemaxindex = 0;
				for (int j = 0; j < pointsfitting.size(); j++) {
					double temp;
					double distancetemp = DistancePointEllipse(pointsfitting[j].x, pointsfitting[j].y, ellipsetemp, temp, temp);
					if (distancetemp > distancemax) {
						distancemax = distancetemp;
						distancemaxindex = j;
					}
				}
				//[3]把距离最大的点erase出去生成新的pointsfitting
				pointsfitting.erase(pointsfitting.begin() + distancemaxindex);
			}
		}
	}
	return false;
}





bool CCaliperGraphicsEllipse::LeastSquareEllipseFilter(const vector<cv::Point2d>& points, InsEllipse& ellipseresult) {
	cv::RotatedRect rect;
	try {
		vector<cv::Point> points_int;
		for (int i = 0; i < points.size(); i++) {
			points_int.push_back(cv::Point(points[i].x, points[i].y));
		}
		rect = cv::fitEllipse(points_int);
	}
	catch (...) {
		ellipseresult = InsEllipse(-1, -1, -1, -1, 0);
		return false;
	}

	if (rect.size.width < 0.000001 || rect.size.height < 0.000001) {
		ellipseresult = InsEllipse(-1, -1, -1, -1, 0);
		return false;
	}
	else {
		ellipseresult = InsEllipse(byCVRotatedRect(rect));
		return true;
	}
}