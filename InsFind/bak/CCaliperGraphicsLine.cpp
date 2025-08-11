#include"pch.h"
#include "CCaliperGraphicsLine.h"
#include "Generic.h"




//【1】
CCaliperGraphics::CCaliperGraphics()
{
	m_pdStart = Point2d(0, 0);
	m_pdEnd = Point2d(0, 0);
	m_pdCenter = Point2d(0, 0);
	m_dAngle = 0;
	m_dLength = 0;
	m_dMeasureLength = 0;
	m_dSigma = 1;
	m_nThreshold = 30;
	m_nTranslation = 1;
	m_nMeasureNums = 1;
	m_vpdSampleLineEndPoints = { Point2d(0,0),Point2d(0,0) };
	m_pdSampleLineStart = { Point2d(-100,-100) };
	m_pdSampleLineEnd = { Point2d(-100,-100) };
	m_nCircleSize = 0;
	m_eAdjustType = AdjustType::None;
}



//【2】直线拟合
void CCaliperGraphics::RansacLineFiler(const vector<Point2d>& points,vector<Point2d>&vpdExceptPoints, double sigma,int Maxiterations)
{
	unsigned int n = points.size();

	if (n < 2)
	{
		return;
	}

	RNG random;
	double bestScore = -1.;
	vector<Point2d>vpdTemp;
	//int iterations = log(1 - 0.99) / (log(1 - (1.00 / n)))*10;
	
	for (int k = 0; k < Maxiterations; k++)
	{
		int i1 = 0, i2 = 0;
		while (i1 == i2)
		{
			i1 = random(n);
			i2 = random(n);
		}
		const cv::Point2d& p1 = points[i1];
		const cv::Point2d& p2 = points[i2];
		Point2d vectorP21 = p2 - p1;
		vectorP21 *= 1. / norm(vectorP21);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			Point2d vectorPi1 = points[i] - p1;
			double d = vectorPi1.y * vectorP21.x - vectorPi1.x * vectorP21.y;//calculate the cosΘ of the two vectors.
			if (fabs(d) < sigma)
			{
				score += 1;
			}
			else
			{
				vpdTemp.push_back(points[i]);
			}
		}
		if (score > bestScore)
		{
			bestScore = score;
			vpdExceptPoints = vpdTemp;
		}
	}
}




//【5】
bool CCaliperGraphics::MissingPointsLineFilter_ForceSave2Points(const vector<Point2d>& points, InsLine& line, int m_nMissingPoints, vector<Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	if (pointsnum >= 2) {
		for (int i = 0; i < pointsnum; i++) {
			if (pointsfitting.size() == 2 || pointsfitting.size() == pointsnum -m_nMissingPoints) {
				if (LeastSquareLineFilter(pointsfitting, line)) {
					pointsused = pointsfitting;
					return true;
				}
				else {
					return false;
				}
			}
			else {
				//[1]用当前点拟合一条直线
				InsLine linetemp;
				if (LeastSquareLineFilter(pointsfitting, linetemp) == false) {
					continue;
				}
				//[2]计算所有点到这条直线的距离
				double distancemax = 0;
				int distancemaxindex = 0;
				for (int j = 0; j < pointsfitting.size(); j++) {
					double distancetemp = insmathobject.distancepointline(pointsfitting[j].x, pointsfitting[j].y, linetemp);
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



bool CCaliperGraphics::MissingPointsLineFilter(const vector<Point2d>& points, InsLine& line,int m_nMissingPoints, vector<Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	if (pointsnum - m_nMissingPoints >= 2) {
		for (int i = 0; i < pointsnum; i++) {
			if (pointsfitting.size() == pointsnum - m_nMissingPoints) {
				if (LeastSquareLineFilter(pointsfitting, line)) {
					pointsused = pointsfitting;
					return true;
				}
				else {
					return false;
				}
			}
			else {
				//[1]用当前点拟合一条直线
				InsLine linetemp;
				if (LeastSquareLineFilter(pointsfitting, linetemp) == false) {
					continue;
				}
				//[2]计算所有点到这条直线的距离
				double distancemax = 0;
				int distancemaxindex = 0;
				for (int j = 0; j < pointsfitting.size(); j++) {
					double distancetemp = insmathobject.distancepointline(pointsfitting[j].x, pointsfitting[j].y, linetemp);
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





bool CCaliperGraphics::LeastSquareLineFilter(const vector<Point2d>& points, InsLine& lineresult) {
	Vec4f lines;
	fitLine(points, lines, DIST_HUBER, 0, 0.01, 0.01);

	if (std::fabs(lines[0]) > 1e-6 || std::fabs(lines[1]) > 1e-6 || std::fabs(lines[2]) > 1e-6 || std::fabs(lines[3]) > 1e-6) {
		if (lines[0]>0.0001) {
			double dK = lines[1] / lines[0];
			double dB = lines[3] - dK * lines[2];
			Point2d pdStart = Point2d(points[0].x, dK * (points[0].x - lines[2]) + lines[3]);
			Point2d pdEnd = Point2d(points[points.size() - 1].x, dK * (points[points.size() - 1].x - lines[2]) + lines[3]);
			lineresult = InsLine(pdStart, pdEnd);
			return true;
		}
		else {
			Point2d pdStart = Point2d(lines[2], lines[3]);
			Point2d pdEnd = Point2d(lines[2], lines[3]+100);
			lineresult = InsLine(pdStart, pdEnd);
			return true;
		}
	}
	return false;
}




//【3】
bool CCaliperGraphics::IsPointInCircle(Point2d pdCenter, Point2d pdPoint)
{
	return  GetPPDistance(pdCenter, pdPoint) <= m_nCircleSize;
}



//【4】创建卡尺
/// <summary>
/// Create a caliper
/// </summary>
/// <param name="InputMat"></param>
/// <param name="pdStart">the expected line's start endpoint</param>
/// <param name="pdEnd">the expected line's end endpoint</param>
/// <param name="dMeasureLength">measure length</param>
/// <param name="dMeasureHeight">measure length</param>
/// <param name="dSigma"></param>
/// <param name="nThreshold"></param>
/// <param name="nTranslation">1: positive, from dark to light; 0: negative, from light to dark</param>
/// <param name="nMesureNums"></param>
void CCaliperGraphics::CreateCaliper(Mat& InputMat, Point2d pdStart, Point2d pdEnd, double dMeasureLength, double dMeasureHeight, double dSigma, int nThreshold, int nTranslation, int nMesureNums)
{
	if (InputMat.empty())
	{
		return;
	}
	InputMat.copyTo(m_mInputMat);
	m_pdStart			= pdStart;
	m_pdEnd				= pdEnd;
	m_pdCenter			= GetPPCenter(pdStart, pdEnd);
	m_dAngle			= GetAngleVecWithX(pdStart, pdEnd);
	m_dLength			= GetPPDistance(pdStart, pdEnd);
	m_dMeasureLength	= dMeasureLength;
	m_dMeasureAngle		= m_dAngle - PI/2;
	m_dMeasureHeight	= dMeasureHeight;
	m_dSigma			= dSigma;
	m_nThreshold		= nThreshold;
	m_nTranslation		= nTranslation;
	m_nMeasureNums		= nMesureNums;
	m_nCircleSize = InputMat.cols / 150;
	//Draw expected the line.
	//DrawArrow(InputMat, pdStart, pdEnd, (int)m_nCircleSize * 5, Cyan, 1);
	//circle(InputMat, pdStart, m_nCircleSize, Yellow, 1, 16);
	//circle(InputMat, pdEnd, m_nCircleSize, Yellow, 1, 16);
	//circle(InputMat, m_pdCenter, m_nCircleSize, Yellow, 1, 16);
	//Draws the sampling line direction
	GetEndPointsOfLine(m_pdCenter, m_dAngle - PI/2, dMeasureLength+100, m_pdSampleLineStart, m_pdSampleLineEnd);
	//DrawArrow(InputMat, m_pdSampleLineStart, m_pdSampleLineEnd, (int)m_nCircleSize * 5, Cyan, 1);
	//circle(InputMat, m_pdSampleLineEnd, m_nCircleSize, Yellow, 1, 16);
	//Draw the equinox lines
	GetEquinoxPointsOfLine(m_pdStart, m_pdEnd, nMesureNums + 1, m_vpdEquinoxPoints);
	RotatedRect rRect;
	Point2d p1, p2;
	//保存卡尺
	Calipers.clear();
	for (int i = 0; i < m_vpdEquinoxPoints.size(); i++)
	{
		GetEndPointsOfLine(m_vpdEquinoxPoints[i], m_dAngle - PI/2, dMeasureLength, p1, p2);
		//DrawArrow(InputMat, p1, p2, (int)m_nCircleSize * 5, Cyan, 1);
		rRect = RotatedRect(m_vpdEquinoxPoints[i], Size2f(dMeasureLength, dMeasureHeight), m_dAngle - PI/2);
		//
		Calipers.push_back(rRect);
		//DrawRectangle(InputMat, rRect, Blue, 1);
	}
}

