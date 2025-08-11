#include"pch.h"
#include "CCaliperGraphicsCircle.h"
#include "Generic.h"


CCaliperGraphicsCircle::CCaliperGraphicsCircle()
{
	m_pdCenter			= cv::Point2d(0, 0);
	m_dRadius			= 0;
	m_dMeasureLength	= 0;
	m_dMeasureHeight	= 0;
	m_dSigma			= 1;
	m_nThreshold		= 30;
	m_nTranslation		= 1;
	m_nMeasureNums		= 0;
	m_pdSampleLineEnd	= cv::Point2d(0, 0);
	m_nCircleSize		= 0;
	m_nSampleDirecion	= 0;
}

bool CCaliperGraphicsCircle::IsPointInCircle(cv::Point2d pdCenter, cv::Point2d pdPoint)
{
	return GetPPDistance(pdCenter, pdPoint) <= m_nCircleSize;
}


void CCaliperGraphicsCircle::CreateCaliper(cv::Mat& InputMat, cv::Point2d pdCenter, double dRadius,double d_angleStart,double d_angleEnd, double dMeasureLength, double dMeasureHeight,
	double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection)
{
	if (InputMat.empty())
	{
		return;
	}
	InputMat.copyTo(m_mInputMat);
	m_pdCenter			= pdCenter;
	m_dRadius			= dRadius;
	m_dMeasureLength	= dMeasureLength;
	m_dMeasureHeight	= dMeasureHeight;
	m_dSigma			= dSigma;
	m_nThreshold		= nThreshold;
	m_nTranslation		= nTranslation;
	m_nMeasureNums		= nMesureNums;
	m_nCircleSize = InputMat.cols / 150;
	m_nSampleDirecion = nSampleDirection;
	//draw the expected circle.
	//circle(InputMat, pdCenter, dRadius, Cyan);
	//circle(InputMat, m_pdCenter, m_nCircleSize, Red, 1, 16);
	//Draw the equinox lines
	//绘制平分点
	GetEquinoxPointsOfCircle(pdCenter, dRadius, d_angleStart, d_angleEnd,m_nMeasureNums, m_vpdEquinoxPoints);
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
			dAngle = GetAngleVecWithX(pdCenter, m_vpdEquinoxPoints[i]);
		}
		else if (m_nSampleDirecion == 0)
		{
			dAngle = GetAngleVecWithX(m_vpdEquinoxPoints[i], pdCenter);	
		}
		GetEndPointsOfLine(m_vpdEquinoxPoints[i], dAngle, m_dMeasureLength, pdStart, pdEnd);
		//DrawArrow(InputMat, pdStart, pdEnd, m_nCircleSize * 5, Cyan,1);
		m_vdMeasureAngle.push_back(dAngle);
		rRect = cv::RotatedRect(m_vpdEquinoxPoints[i], cv::Size2f(dMeasureLength, dMeasureHeight), dAngle);
		Calipers.push_back(rRect);
		//DrawRectangle(InputMat, rRect, Blue, 1);
	}

	//Draws the sampling line direction
	dAngle = m_nSampleDirecion == 1 ? 0 : PI*2;
	int nIndex = 0;
	GetEndPointsOfLine(m_vpdEquinoxPoints[nIndex], dAngle, dMeasureLength, pdStart, m_pdSampleLineEnd);
	m_pdSampleLineCenter = m_vpdEquinoxPoints[nIndex];
	//DrawArrow(InputMat, pdStart, m_pdSampleLineEnd, m_nCircleSize * 5, Cyan,1);
	//circle(InputMat, m_pdSampleLineEnd, m_nCircleSize, Red, 1, 16);
}



double CCaliperGraphicsCircle::distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}


vector<double> CCaliperGraphicsCircle::binaryEquationGetkb(double x1, double y1, double x2, double y2) {
	double k = (y1 - y2) / (x1 - x2);
	double b = (x1 * y2 - x2 * y1) / (x1 - x2);
	return{ k,b };
}

vector<double> CCaliperGraphicsCircle::quadEquationGetx(double a, double  b, double  c) {
	vector<double> xArr;
	double result = pow(b, 2) - 4 * a * c;
	if (result > 0) {
		xArr.push_back((-b + sqrt(result)) / (2 * a));
		xArr.push_back((-b - sqrt(result)) / (2 * a));
	}
	else if (result == 0) {
		xArr.push_back(-b / (2 * a));
	}
	return xArr;
}

bool CCaliperGraphicsCircle::pointOnLineSegment(double x1, double y1, double x2, double y2, double x, double y) {
	// 判断点是否在线段的端点上
	if ((x == x1 && y == y1) || (x == x2 && y == y2)) {
		return true;
	}

	// 计算点到线段两个端点的距离
	double dist1 = sqrt(pow(x - x1, 2) + pow(y - y1, 2));
	double dist2 = sqrt(pow(x - x2, 2) + pow(y - y2, 2));

	// 判断点是否在线段的中间部分
	double lineLength = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
	if (abs(dist1 + dist2 - lineLength) < 0.1) {
		return true;
	}

	return false;
}

bool CCaliperGraphicsCircle::onsegment(cv::Point2f Q, InsLine L)
{
	cv::Point2d end = L.getEnd();
	return pointOnLineSegment(L.start.x, L.start.y, end.x, end.y, Q.x, Q.y);
}

bool CCaliperGraphicsCircle::IntersectLineCircleTool(InsLine line, InsCircle circle, vector<cv::Point2f>& pointsintersection) {
	pointsintersection.clear();
	//
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) != 0 &&
		abs((line.start.y - end.y) / (line.start.x - end.x)) < 10000) {
		//普通直线
		vector<double> kbArr = binaryEquationGetkb(line.start.x, line.start.y, end.x, end.y);
		double k = kbArr[0];
		double b = kbArr[1];

		double aX = 1 + k * k;
		double bX = 2 * k * (b - circle.center.y) - 2 * circle.center.x;
		double cX = circle.center.x * circle.center.x + (b - circle.center.y) * (b - circle.center.y) - circle.radius * circle.radius;

		pointsintersection.clear();
		vector<double> xArr = quadEquationGetx(aX, bX, cX);
		for (int i = 0; i < xArr.size(); i++) {
			double y = k * xArr[i] + b;
			pointsintersection.push_back(cv::Point2f(xArr[i], y));
		}
	}
	else {
		//平行于y轴的直线
		if (line.start.x > circle.center.x + circle.radius || line.start.x < circle.center.x - circle.radius) {
			//无交点
			return true;
		}
		else if (line.start.x == circle.center.x + circle.radius || line.start.x == circle.center.x - circle.radius) {
			//一个交点
			pointsintersection.push_back(cv::Point2f(line.start.x, circle.center.y));
			return true;
		}
		else {
			//两个交点
			double d = sqrt(circle.radius*circle.radius - (line.start.x - circle.center.x)*(line.start.x - circle.center.x));
			pointsintersection.push_back(cv::Point2f(line.start.x, circle.center.y + d));
			pointsintersection.push_back(cv::Point2f(line.start.x, circle.center.y - d));
			return true;
		}
	}

	return true;
}
bool CCaliperGraphicsCircle::IntersectSegmentCircleTool(InsLine segment, InsCircle circle, vector<cv::Point2f>& pointsintersection) {

	pointsintersection.clear();
	//
	vector<cv::Point2f> points;
	IntersectLineCircleTool(segment, circle, points);
	//判断交点是否在线段AB上即可 
	for (int i = 0; i < points.size(); i++) {
		if (onsegment(points[i], segment)) {
			pointsintersection.push_back(points[i]);
		}
	}
	if (pointsintersection.size() > 0)
		return true;
	else
		return false;

}



double CCaliperGraphicsCircle::DistancePointCircleTool(cv::Point2f Point, InsCircle circle) {

	double dist = distance_pp(Point, circle.center);
	if (dist - circle.radius < -0.001) {
		//点在圆内
		return circle.radius - distance_pp(circle.center, Point);
	}
	else if (abs(dist - circle.radius) < 0.001) {
		//点在圆上
		return 0;

	}
	else {
		//
		vector<cv::Point2f> interpoints;
		IntersectSegmentCircleTool(InsLine(circle.center, Point), circle, interpoints);
		if (interpoints.size() > 0) {
		}
		return dist - circle.radius;
	}
	return -1;
}




//【2】
void CCaliperGraphicsCircle::FitCircleWithHype(vector<cv::Point2d> pdPoints, cv::Point2d& pdCenter, double& dRadius)
{
	int nSize = pdPoints.size();
	if (nSize < 3)
	{
		return;
	}
	vector<double>vdX;
	vector<double>vdY;
	double dMeanX = 0, dMeanY = 0;
	for (cv::Point2f p : pdPoints)
	{
		vdX.push_back(p.x);
		vdY.push_back(p.y);
		dMeanX += p.x;
		dMeanY += p.y;
	}
	dMeanX /= (nSize * 1.);
	dMeanY /= (nSize * 1.);

	double Xi = 0, Yi = 0, Zi = 0;
	double Mz = 0, Mxy = 0, Mxx = 0, Myy = 0, Mxz = 0, Myz = 0, Mzz = 0, Cov_xy = 0, Var_z = 0;
	double A0 = 0, A1 = 0, A2 = 0, A22 = 0;
	double Dy = 0, xnew = 0, x = 0, ynew = 0, y = 0;
	double DET = 0, Xcenter = 0, Ycenter = 0;
	for (int i = 0; i < nSize; i++)
	{
		Xi = vdX[i] - dMeanX;   //  centered x-coordinates
		Yi = vdY[i] - dMeanY;   //  centered y-coordinates
		Zi = Xi * Xi + Yi * Yi;

		Mxy += Xi * Yi;
		Mxx += Xi * Xi;
		Myy += Yi * Yi;
		Mxz += Xi * Zi;
		Myz += Yi * Zi;
		Mzz += Zi * Zi;
	}
	Mxx /= (nSize * 1.);
	Myy /= (nSize * 1.);
	Mxy /= (nSize * 1.);
	Mxz /= (nSize * 1.);
	Myz /= (nSize * 1.);
	Mzz /= (nSize * 1.);

	Mz = Mxx + Myy;
	Cov_xy = Mxx * Myy - Mxy * Mxy;
	Var_z = Mzz - Mz * Mz;

	A2 = 4.0 * Cov_xy - 3.0 * Mz * Mz - Mzz;
	A1 = Var_z * Mz + 4.0 * Cov_xy * Mz - Mxz * Mxz - Myz * Myz;
	A0 = Mxz * (Mxz * Myy - Myz * Mxy) + Myz * (Myz * Mxx - Mxz * Mxy) - Var_z * Cov_xy;
	A22 = A2 + A2;

	//    finding the root of the characteristic polynomial
//    using Newton's method starting at x=0  
//     (it is guaranteed to converge to the right root)
	x = 0., y = A0;
	for (int i = 0; i < 99; i++)  // usually, 4-6 iterations are enough
	{
		Dy = A1 + x * (A22 + 16. * x * x);
		xnew = x - y / Dy;
		if ((xnew == x) || (!isfinite(xnew)))
		{
			break;
		}
		ynew = A0 + xnew * (A1 + xnew * (A2 + 4.0 * xnew * xnew));
		if (abs(ynew) >= abs(y))
		{
			break;
		}
		x = xnew;  y = ynew;
	}

	DET = x * x - x * Mz + Cov_xy;
	Xcenter = (Mxz * (Myy - x) - Myz * Mxy) / DET / 2.0;
	Ycenter = (Myz * (Mxx - x) - Mxz * Mxy) / DET / 2.0;
	dRadius = sqrt(Xcenter * Xcenter + Ycenter * Ycenter + Mz - x - x);
	pdCenter = cv::Point2f(Xcenter + dMeanX, Ycenter + dMeanY);

}


//【3】
bool CCaliperGraphicsCircle::FitCircleWithLeastSquare(vector<cv::Point2d> pdPoints, cv::Point2d& pdCenter, double& dRadius)
{
	int nSize = pdPoints.size();
	if (nSize < 3)
	{
		return false;
	}
	double X1 = 0.0;
	double Y1 = 0.0;
	double X2 = 0.0;
	double Y2 = 0.0;
	double X3 = 0.0;
	double Y3 = 0.0;
	double X1Y1 = 0.0;
	double X1Y2 = 0.0;
	double X2Y1 = 0.0;
	for (cv::Point2f p : pdPoints)
	{
		X1 = X1 + p.x;
		Y1 = Y1 + p.y;
		X2 = X2 + p.x * p.x;
		Y2 = Y2 + p.y * p.y;
		X3 = X3 + p.x * p.x * p.x;
		Y3 = Y3 + p.y * p.y * p.y;
		X1Y1 = X1Y1 + p.x * p.y;
		X1Y2 = X1Y2 + p.x * p.y * p.y;
		X2Y1 = X2Y1 + p.x * p.x * p.y;
	}
	double C = 0.0;
	double D = 0.0;
	double E = 0.0;
	double G = 0.0;
	double H = 0.0;
	double a = 0.0;
	double b = 0.0;
	double c = 0.0;
	C = nSize * X2 - X1 * X1;
	D = nSize * X1Y1 - X1 * Y1;
	E = nSize * X3 + nSize * X1Y2 - (X2 + Y2) * X1;
	G = nSize * Y2 - Y1 * Y1;
	H = nSize * X2Y1 + nSize * Y3 - (X2 + Y2) * Y1;
	a = (H * D - E * G) / (C * G - D * D);
	b = (H * C - E * D) / (D * D - G * C);
	c = -(a * X1 + b * Y1 + X2 + Y2) / nSize;
	double A = 0.0;
	double B = 0.0;
	double R = 0.0;
	A = a / (-2);
	B = b / (-2);
	R = double(sqrt(a * a + b * b - 4 * c) / 2);
	pdCenter.x = A;
	pdCenter.y = B;
	dRadius = R;
	return true;
}


//【4】
void CCaliperGraphicsCircle::RansacCircleFiler(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints, double sigma, int Maxiterations)
{
	unsigned int n = points.size();
	if (n < 3)
	{
		return;
	}

	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point2d>vpdTemp;

	for (int k = 0; k < Maxiterations; k++)
	{
		int i1 = 0, i2 = 0, i3 = 0;
		cv::Point2f p1(0, 0), p2(0, 0), p3(0, 0);
		while (true)
		{
			i1 = random(n);
			i2 = random(n);
			i3 = random(n);
			if ((i1 != i2 && i1 != i3 && i2 != i3))
			{
				if ((points[i1].y != points[i2].y) && (points[i1].y != points[i3].y))
				{
					break;
				}
			}
		}
		p1 = points[i1];
		p2 = points[i2];
		p3 = points[i3];

		//use three points to caculate a circle
		cv::Point2d pdP12 = GetPPCenter(p1, p2);
		double dK1 = -1 / GetLineSlope(p1, p2);
		double dB1 = pdP12.y - dK1 * pdP12.x;
		cv::Point2d pdP13 = GetPPCenter(p1, p3);
		double dK2 = -1 / GetLineSlope(p1, p3);
		double dB2 = pdP13.y - dK2 * pdP13.x;
		cv::Point2d pdCenter(0, 0);
		pdCenter.x = (dB2 - dB1) / (dK1 - dK2);
		pdCenter.y = dK1 * pdCenter.x + dB1;
		double dR = GetPPDistance(pdCenter, p1);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			double d = dR - GetPPDistance(points[i], pdCenter);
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



double CCaliperGraphicsCircle::distancepointcircle_pow(double x, double y, InsCircle circle) {
	float circlex = circle.center.x;
	float circley = circle.center.y;
	float circler = circle.radius;


	double dist = sqrt(pow(x - circlex, 2) + pow(y - circley, 2));

	//
	if (dist - circler < -1e-6) {
		//点在圆内
		return pow(circler - dist, 2);
	}
	else if (abs(dist - circler) < 1e-6) {
		//点在圆上
		return 0;

	}
	else {

		float linestartx = circlex;
		float linestarty = circley;
		float lineendx = x;
		float lineendy = y;

		if (fabs(linestartx - lineendx) > 1e-6) {
			//普通直线
			double k = (linestarty - lineendy) / (linestartx - lineendx);
			double b = (linestartx * lineendy - lineendx * linestarty) / (linestartx - lineendx);

			double aX = 1 + k * k;
			double bX = 2 * k * (b - circley) - 2 * circlex;
			double cX = circlex * circlex + (b - circley) * (b - circley) - circler * circler;

			double xArr, y;
			double result = pow(bX, 2) - 4 * aX * cX;
			if (result > 0) {
				xArr = (-bX + sqrt(result)) / (2 * aX);
				y = k * xArr + b;
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
					return pow(dist - circler, 2);
				}

				xArr = (-bX - sqrt(result)) / (2 * aX);
				y = k * xArr + b;
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
					return pow(dist - circler, 2);
				}

			}
			else if (result == 0) {
				xArr = -bX / (2 * aX);
				y = k * xArr + b;
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
					return pow(dist - circler, 2);
				}
			}
			else {
				return MaxDouble;
			}
		}
		else {
			//平行于y轴的直线
			if (linestartx > circlex + circler || linestartx < circlex - circler) {
				//无交点
				return MaxDouble;
			}
			else if (linestartx == circlex + circler || linestartx == circlex - circler) {
				//一个交点
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley)) {
					return pow(dist - circler, 2);
				}
			}
			else {
				//两个交点
				double d = sqrt(circler*circler - (linestartx - circlex)*(linestartx - circlex));
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley + d)) {
					return pow(dist - circler, 2);
				}
				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley - d)) {
					return pow(dist - circler, 2);
				}
			}
		}
	}
	return -1;
}

void CCaliperGraphicsCircle::fitCircle2D_wods(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
{
	int count_missing_permutations = missing_permutations.size();


	circleresults.resize(count_missing_permutations);
	rmss.resize(count_missing_permutations);

	if (count_missing_permutations == 0) {
		return;
	}

	int count = points.size();
	int i, j;
	double X1 = 0.0, Y1 = 0.0, X2 = 0.0, Y2 = 0.0, X3 = 0.0, Y3 = 0.0, X1Y1 = 0.0, X1Y2 = 0.0, X2Y1 = 0.0;
	double X1_temp, Y1_temp, X2_temp, Y2_temp, X3_temp, Y3_temp, X1Y1_temp, X1Y2_temp, X2Y1_temp;
	double C, D, E, G, H, a, b, c, A, B, R;

	for (int i = 0; i < count; i++)
	{
		X1 += points[i].x;
		Y1 += points[i].y;
		X2 += points[i].x * points[i].x;
		Y2 += points[i].y * points[i].y;
		X3 += points[i].x * points[i].x * points[i].x;
		Y3 += points[i].y * points[i].y * points[i].y;
		X1Y1 += points[i].x * points[i].y;
		X1Y2 += points[i].x * points[i].y * points[i].y;
		X2Y1 += points[i].x * points[i].x * points[i].y;
	}


	int count_missing = missing_permutations[0].size();
	int count_sum = count - count_missing;
	int index;


	//
	for (i = 0; i < count_missing_permutations; i++) {
		X1_temp = X1;
		Y1_temp = Y1;
		X2_temp = X2;
		Y2_temp = Y2;
		X3_temp = X3;
		Y3_temp = Y3;
		X1Y1_temp = X1Y1;
		X1Y2_temp = X1Y2;
		X2Y1_temp = X2Y1;
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			//
			X1_temp -= points[index].x;
			Y1_temp -= points[index].y;
			X2_temp -= points[index].x * points[index].x;
			Y2_temp -= points[index].y * points[index].y;
			X3_temp -= points[index].x * points[index].x * points[index].x;
			Y3_temp -= points[index].y * points[index].y * points[index].y;
			X1Y1_temp -= points[index].x * points[index].y;
			X1Y2_temp -= points[index].x * points[index].y * points[index].y;
			X2Y1_temp -= points[index].x * points[index].x * points[index].y;
		}
		//
		C = count_sum * X2_temp - X1_temp * X1_temp;
		D = count_sum * X1Y1_temp - X1_temp * Y1_temp;
		E = count_sum * X3_temp + count_sum * X1Y2_temp - (X2_temp + Y2_temp) * X1_temp;
		G = count_sum * Y2_temp - Y1_temp * Y1_temp;
		H = count_sum * X2Y1_temp + count_sum * Y3_temp - (X2_temp + Y2_temp) * Y1_temp;
		a = (H * D - E * G) / (C * G - D * D);
		b = (H * C - E * D) / (D * D - G * C);
		c = -(a * X1_temp + b * Y1_temp + X2_temp + Y2_temp) / count_sum;
		A = a / (-2);
		B = b / (-2);
		R = double(sqrt(a * a + b * b - 4 * c) / 2);

		//
		circleresults[i].center.x = A;
		circleresults[i].center.y = B;
		circleresults[i].radius = R;
		//
		float rms = 0;
		for (j = 0; j < count; j++) {
			rms += distancepointcircle_pow(points[j].x, points[j].y, circleresults[i]);
			//rms += pow(DistancePointCircleTool(points[j], circleresults[i]),2);
		}
		//
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			rms -= distancepointcircle_pow(points[index].x, points[index].y, circleresults[i]);
			//rms -= pow(DistancePointCircleTool(points[index], circleresults[i]),2);
		}
		rmss[i] = rms;
	}
	return;
}




//bool CCaliperGraphicsCircle::MissingPointsCircleFilter_ForceSave3Points(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum >= 3) {
//		for (int i = 0; i < pointsnum; i++) {
//			if (pointsfitting.size() == 3 || pointsfitting.size() == pointsnum - m_nMissingPoints) {
//				if (LeastSquareCircleFilter(pointsfitting, circle)) {
//					pointsused = pointsfitting;
//					return true;
//				}
//				else {
//					return false;
//				}
//			}
//			else {
//				//[1]用当前点拟合一个圆
//				InsCircle circletemp;
//				if (LeastSquareCircleFilter(pointsfitting, circletemp) == false) {
//					continue;
//				}
//				//[2]计算所有点到这个圆的距离
//				double distancemax = 0;
//				int distancemaxindex = 0;
//				for (int j = 0; j < pointsfitting.size(); j++) {
//					double distancetemp = DistancePointCircleTool(pointsfitting[j], circletemp);
//					if (distancetemp > distancemax) {
//						distancemax = distancetemp;
//						distancemaxindex = j;
//					}
//				}
//				//[3]把距离最大的点erase出去生成新的pointsfitting
//				pointsfitting.erase(pointsfitting.begin() + distancemaxindex);
//			}
//		}
//	}
//
//	return false;
//}


//bool CCaliperGraphicsCircle::MissingPointsCircleFilter_ForceSave3Points(const vector<Point2d>& points, InsCircle& circle,int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum >= 3) {
//		vector<vector<int>> permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, max(3, pointsnum - m_nMissingPoints), current, permutations);
//		//
//		vector<double> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < permutations.size(); i++) {
//			vector<Point2d> pointsfittingtemp;
//			for (int k = 0; k < permutations[i].size(); k++) {
//				pointsfittingtemp.push_back(points[permutations[i][k]]);
//			}
//			//
//			InsCircle circletemp;
//			if (LeastSquareCircleFilter(pointsfittingtemp, circletemp) == false) {
//				rmss.push_back(MaxDouble);
//				circles.push_back(circletemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			if (pointsfittingtemp.size() > 3) {
//				for (int k = 0; k < pointsfittingtemp.size(); k++) {
//					double ptemp;
//					rmstemp += pow(DistancePointCircleTool(pointsfittingtemp[k], circletemp), 2);
//					//rmstemp += abs(insmathobject.DistancePointCircle(points[k].x, points[k].y, circletemp, ptemp, ptemp));
//				}
//			}
//			else {
//				for (int k = 0; k < points.size(); k++) {
//					double ptemp;
//					rmstemp += pow(DistancePointCircleTool(points[k], circletemp), 2);
//					//rmstemp += abs(insmathobject.DistancePointCircle(points[k].x, points[k].y, circletemp, ptemp, ptemp));
//				}
//			}
//			//
//			rmss.push_back(rmstemp);
//			circles.push_back(circletemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		circle = circles[index];
//		for (int i = 0; i < permutations[index].size(); i++) {
//			pointsused.push_back(points[permutations[index][i]]);
//		}
//		return true;
//	}
//
//	return false;
//}



//bool CCaliperGraphicsCircle::MissingPointsCircleFilter_ForceSave3Points(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum >= 3) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, min(pointsnum - 3,m_nMissingPoints), current, missing_permutations);
//		//
//		vector<double> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < missing_permutations.size(); i++) {
//			vector<Point2d> pointsfittingtemp = points;
//			//
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
//			for (int index : missing_permutations[i]) {
//				if (index >= 0 && index < pointsfittingtemp.size()) {
//					pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
//				}
//			}
//			//
//			InsCircle circletemp;
//			if (LeastSquareCircleFilter(pointsfittingtemp, circletemp) == false) {
//				rmss.push_back(MaxDouble);
//				circles.push_back(circletemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			for (int k = 0; k < pointsfittingtemp.size(); k++) {
//				double ptemp;
//				rmstemp += abs(DistancePointCircleTool(pointsfittingtemp[k], circletemp));
//			}
//			rmss.push_back(rmstemp);
//			circles.push_back(circletemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		circle = circles[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		return true;
//	}
//
//	return false;
//}



bool CCaliperGraphicsCircle::MissingPointsCircleFilter_ForceSave3Points(const vector<cv::Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	m_nMissingPoints = min(pointsnum - 3, m_nMissingPoints);
	//
	return this->MissingPointsCircleFilter(points, circle, m_nMissingPoints,pointsused);
}




//bool CCaliperGraphicsCircle::MissingPointsCircleFilter(const vector<Point2d>& points,  InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum -m_nMissingPoints >= 3) {
//		for (int i = 0; i < pointsnum; i++) {
//			if (pointsfitting.size() == pointsnum - m_nMissingPoints) {
//				if (this->LeastSquareCircleFilter(pointsfitting, circle)) {
//					pointsused = pointsfitting;
//					return true;
//				}
//				else {
//					return false;
//				}
//			}
//			else {
//				//[1]用当前点拟合一个圆
//				InsCircle circletemp;
//				if (this->LeastSquareCircleFilter(pointsfitting, circletemp) == false) {
//					continue;
//				}
//				//[2]计算所有点到这条直线的距离
//				double distancemax = 0;
//				int distancemaxindex = 0;
//				for (int j = 0; j < pointsfitting.size(); j++) {
//					double distancetemp = DistancePointCircleTool(pointsfitting[j], circletemp);
//					if (distancetemp > distancemax) {
//						distancemax = distancetemp;
//						distancemaxindex = j;
//					}
//				}
//				//[3]把距离最大的点erase出去生成新的pointsfitting
//				pointsfitting.erase(pointsfitting.begin() + distancemaxindex);
//			}
//		}
//	}
//	return false;
//}


//bool CCaliperGraphicsCircle::MissingPointsCircleFilter(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - m_nMissingPoints >= 3) {
//		vector<vector<int>> permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, pointsnum - m_nMissingPoints, current, permutations);
//		//
//		vector<double> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < permutations.size(); i++) {
//			vector<Point2d> pointsfittingtemp;
//			for (int k = 0; k < permutations[i].size(); k++) {
//				pointsfittingtemp.push_back(points[permutations[i][k]]);
//			}
//			//
//			InsCircle circletemp;
//			if (LeastSquareCircleFilter(pointsfittingtemp, circletemp) == false) {
//				rmss.push_back(MaxDouble);
//				circles.push_back(circletemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			if (pointsfittingtemp.size() > 3) {
//				for (int k = 0; k < pointsfittingtemp.size(); k++) {
//					double ptemp;
//					rmstemp += pow(DistancePointCircleTool(pointsfittingtemp[k], circletemp), 2);
//					//rmstemp += abs(insmathobject.DistancePointCircle(points[k].x, points[k].y, circletemp, ptemp, ptemp));
//				}
//			}
//			else {
//				for (int k = 0; k < points.size(); k++) {
//					double ptemp;
//					rmstemp += pow(DistancePointCircleTool(points[k], circletemp), 2);
//					//rmstemp += abs(insmathobject.DistancePointCircle(points[k].x, points[k].y, circletemp, ptemp, ptemp));
//				}
//			}
//			//
//			rmss.push_back(rmstemp);
//			circles.push_back(circletemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		circle = circles[index];
//		for (int i = 0; i < permutations[index].size(); i++) {
//			pointsused.push_back(points[permutations[index][i]]);
//		}
//		return true;
//	}
//	return false;
//}



//bool CCaliperGraphicsCircle::MissingPointsCircleFilter(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - m_nMissingPoints >= 3) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, m_nMissingPoints, current, missing_permutations);
//		//
//		vector<double> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < missing_permutations.size(); i++) {
//			vector<Point2d> pointsfittingtemp = points;
//			//
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
//			for (int index : missing_permutations[i]) {
//				if (index >= 0 && index < pointsfittingtemp.size()) {
//					pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
//				}
//			}
//			//
//			InsCircle circletemp;
//			if (LeastSquareCircleFilter(pointsfittingtemp, circletemp) == false) {
//				rmss.push_back(MaxDouble);
//				circles.push_back(circletemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			for (int k = 0; k < pointsfittingtemp.size(); k++) {
//				double ptemp;
//				rmstemp += abs(DistancePointCircleTool(pointsfittingtemp[k], circletemp));
//			}
//			//
//			rmss.push_back(rmstemp);
//			circles.push_back(circletemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		circle = circles[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		return true;
//	}
//	return false;
//}


//【在用版本】

//bool CCaliperGraphicsCircle::MissingPointsCircleFilter(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2d> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - m_nMissingPoints >= 3) {
//		if (m_nMissingPoints < 4) {
//			vector<vector<int>> missing_permutations;
//			std::vector<int> current;
//			generateCombinations(pointsnum, m_nMissingPoints, current, missing_permutations);
//			//
//			vector<float> rmss;
//			vector<InsCircle> circles;
//			//计算所有可能取点组合的rms
//			fitCircle2D_wods(points, missing_permutations, circles, rmss);
//			//取rms最小的组合
//			int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//			circle = circles[index];
//			pointsused = points;
//			//
//			std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//			for (int index0 : missing_permutations[index]) {
//				if (index0 >= 0 && index0 < pointsused.size()) {
//					pointsused.erase(pointsused.begin() + index0);
//				}
//			}
//			return true;
//		}
//		else {
//			std::vector<int> current;
//			vector<vector<int>> missing_permutations;
//			//计算丢失四个点时的最优拟合结果
//			generateCombinations(pointsnum, 4, current, missing_permutations);
//			vector<float> rmss;
//			vector<InsCircle> circles;
//			fitCircle2D_wods(points, missing_permutations, circles, rmss);
//			int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//			InsCircle circle_temp = circles[index];
//			vector<Point2d> pointsused_temp = points;
//			std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//			for (int index0 : missing_permutations[index]) {
//				if (index0 >= 0 && index0 < pointsused_temp.size()) {
//					pointsused_temp.erase(pointsused_temp.begin() + index0);
//				}
//			}
//			//计算pointsused_temp到circle_temp的距离，对距离做从大到小排序
//			std::vector<std::pair<int, float>> distances_temp;
//			for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
//				distances_temp.push_back(std::make_pair(index0, distancepointcircle_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, circle_temp)));
//			}
//			std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//				return left.second > right.second;
//			});
//			//去除排序前this->m_nMissingPoints-4的点
//			vector<int> eraseindexes;
//			for (int index0 = 0; index0 < m_nMissingPoints - 4; index0++) {
//				eraseindexes.push_back(distances_temp[index0].first);
//			}
//			std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
//			for (int index0 : eraseindexes) {
//				if (index0 >= 0 && index0 < pointsused_temp.size()) {
//					pointsused_temp.erase(pointsused_temp.begin() + index0);
//				}
//			}
//			//
//			cv::Point2d center__;
//			this->FitCircleWithLeastSquare(pointsused_temp, center__, circle.radius);
//			circle.center.x = center__.x;
//			circle.center.y = center__.y;
//			pointsused = pointsused_temp;
//			return true;
//		}
//	}
//	return false;
//}



//【0321测试版本】
#include <numeric>
static vector<int> sort_indexes_as(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}



static vector<int> sort_indexes_ds(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] > v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}


void  CCaliperGraphicsCircle::generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations) {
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



void  CCaliperGraphicsCircle::generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start) {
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




void CCaliperGraphicsCircle::fitCircle2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
{
	int count_missing_permutations = missing_permutations.size();

	circleresults.resize(count_missing_permutations);
	rmss.resize(count_missing_permutations);

	if (count_missing_permutations == 0) {
		return;
	}

	int count = points.size();
	int i, j;
	double X1 = 0.0, Y1 = 0.0, X2 = 0.0, Y2 = 0.0, X3 = 0.0, Y3 = 0.0, X1Y1 = 0.0, X1Y2 = 0.0, X2Y1 = 0.0;
	double X1_temp, Y1_temp, X2_temp, Y2_temp, X3_temp, Y3_temp, X1Y1_temp, X1Y2_temp, X2Y1_temp;
	double C, D, E, G, H, a, b, c, A, B, R;



	double* pointsx = new double[count];
	double* pointsy = new double[count];
	double* pointsxx = new double[count];
	double* pointsyy = new double[count];
	double* pointsxxx = new double[count];
	double* pointsyyy = new double[count];
	double* pointsxy = new double[count];
	double* pointsxyy = new double[count];
	double* pointsxxy = new double[count];

	double xtemp, ytemp;



	for (int i = 0; i < count; i++)
	{
		xtemp = points[i].x;
		ytemp = points[i].y;

		pointsx[i] = xtemp;
		pointsy[i] = ytemp;
		pointsxx[i] = xtemp * xtemp;
		pointsyy[i] = ytemp * ytemp;
		pointsxxx[i] = xtemp * xtemp* xtemp;
		pointsyyy[i] = ytemp * ytemp* ytemp;
		pointsxy[i] = xtemp * ytemp;
		pointsxyy[i] = xtemp * ytemp*ytemp;
		pointsxxy[i] = xtemp * xtemp*ytemp;

		X1 += xtemp;
		Y1 += ytemp;
		X2 += pointsxx[i];
		Y2 += pointsyy[i];
		X3 += pointsxxx[i];
		Y3 += pointsyyy[i];
		X1Y1 += pointsxy[i];
		X1Y2 += pointsxyy[i];
		X2Y1 += pointsxxy[i];
	}
	int count_missing = missing_permutations[0].size();
	int count_sum = count - count_missing;
	int index;


	//
	double* X1_temps = new double[count_missing_permutations];
	double* Y1_temps = new double[count_missing_permutations];
	double* X2_temps = new double[count_missing_permutations];
	double* Y2_temps = new double[count_missing_permutations];
	double* X3_temps = new double[count_missing_permutations];
	double* Y3_temps = new double[count_missing_permutations];
	double* X1Y1_temps = new double[count_missing_permutations];
	double* X1Y2_temps = new double[count_missing_permutations];
	double* X2Y1_temps = new double[count_missing_permutations];




	for (i = 0; i < count_missing_permutations; i++) {
		X1_temp = X1;
		Y1_temp = Y1;
		X2_temp = X2;
		Y2_temp = Y2;
		X3_temp = X3;
		Y3_temp = Y3;
		X1Y1_temp = X1Y1;
		X1Y2_temp = X1Y2;
		X2Y1_temp = X2Y1;
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			//
			X1_temp -= pointsx[index];
			Y1_temp -= pointsy[index];
			X2_temp -= pointsxx[index];
			Y2_temp -= pointsyy[index];
			X3_temp -= pointsxxx[index];
			Y3_temp -= pointsyyy[index];
			X1Y1_temp -= pointsxy[index];
			X1Y2_temp -= pointsxyy[index];
			X2Y1_temp -= pointsxxy[index];
		}
		X1_temps[i] = X1_temp;
		Y1_temps[i] = Y1_temp;
		X2_temps[i] = X2_temp;
		Y2_temps[i] = Y2_temp;
		X3_temps[i] = X3_temp;
		Y3_temps[i] = Y3_temp;
		X1Y1_temps[i] = X1Y1_temp;
		X1Y2_temps[i] = X1Y2_temp;
		X2Y1_temps[i] = X2Y1_temp;
	}


	//__m256 C_data = _mm256_set1_ps(count_sum);
	//__m256 Fu1_data = _mm256_set1_ps(-1);
	//__m256 Fu2_data = _mm256_set1_ps(-2);
	//__m256 Four_data = _mm256_set1_ps(4);
	//__m256 Two_data = _mm256_set1_ps(2);
	//
	double* circleresult_centerx = new  double[count_missing_permutations];
	double* circleresult_centery = new  double[count_missing_permutations];
	double* circleresult_radius = new  double[count_missing_permutations];
	//
	i = 0;
	//for (; i < count_missing_permutations - 7; i += 8) {
	//	__m256 X1_temps_data = _mm256_load_ps(X1_temps + i);
	//	__m256 Y1_temps_data = _mm256_load_ps(Y1_temps + i);
	//	__m256 X2_temps_data = _mm256_load_ps(X2_temps + i);
	//	__m256 Y2_temps_data = _mm256_load_ps(Y2_temps + i);
	//	__m256 X3_temps_data = _mm256_load_ps(X3_temps + i);
	//	__m256 Y3_temps_data = _mm256_load_ps(Y3_temps + i);
	//	__m256 X1Y1_temps_data = _mm256_load_ps(X1Y1_temps + i);
	//	__m256 X1Y2_temps_data = _mm256_load_ps(X1Y2_temps + i);
	//	__m256 X2Y1_temps_data = _mm256_load_ps(X2Y1_temps + i);
	//	//
	//	__m256 C = _mm256_sub_ps(_mm256_mul_ps(C_data, X2_temps_data), _mm256_mul_ps(X1_temps_data, X1_temps_data));
	//	__m256 D = _mm256_sub_ps(_mm256_mul_ps(C_data, X1Y1_temps_data), _mm256_mul_ps(X1_temps_data, Y1_temps_data));
	//	__m256 E = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(C_data, X3_temps_data), _mm256_mul_ps(C_data, X1Y2_temps_data)), _mm256_mul_ps(_mm256_add_ps(X2_temps_data, Y2_temps_data), X1_temps_data));
	//	//
	//	__m256 G = _mm256_sub_ps(_mm256_mul_ps(C_data, Y2_temps_data), _mm256_mul_ps(Y1_temps_data, Y1_temps_data));
	//	__m256 H = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(C_data, X2Y1_temps_data), _mm256_mul_ps(C_data, Y3_temps_data)), _mm256_mul_ps(_mm256_add_ps(X2_temps_data, Y2_temps_data), Y1_temps_data));
	//	//
	//	__m256 a = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(H, D), _mm256_mul_ps(E, G)), _mm256_sub_ps(_mm256_mul_ps(C, G), _mm256_mul_ps(D, D)));
	//	__m256 b = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(H, C), _mm256_mul_ps(E, D)), _mm256_sub_ps(_mm256_mul_ps(D, D), _mm256_mul_ps(C, G)));
	//	__m256 c = _mm256_div_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(a, X1_temps_data), _mm256_mul_ps(b, Y1_temps_data)), _mm256_add_ps(X2_temps_data, Y2_temps_data)), _mm256_mul_ps(C_data, Fu1_data));
	//	//
	//	__m256 centerx_data = _mm256_div_ps(a, Fu2_data);
	//	__m256 centery_data = _mm256_div_ps(b, Fu2_data);
	//	__m256 radius_data = _mm256_div_ps(_mm256_sqrt_ps(_mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(a, a), _mm256_mul_ps(b, b)), _mm256_mul_ps(Four_data, c))), Two_data);
	//	//
	//	_mm256_storeu_ps(circleresult_centerx + i, centerx_data);
	//	_mm256_storeu_ps(circleresult_centery + i, centery_data);
	//	_mm256_storeu_ps(circleresult_radius + i, radius_data);
	//}
	for (; i < count_missing_permutations; i++) {
		//
		C = count_sum * X2_temps[i] - X1_temps[i] * X1_temps[i];
		D = count_sum * X1Y1_temps[i] - X1_temps[i] * Y1_temps[i];
		E = count_sum * X3_temps[i] + count_sum * X1Y2_temps[i] - (X2_temps[i] + Y2_temps[i]) * X1_temps[i];
		G = count_sum * Y2_temps[i] - Y1_temps[i] * Y1_temps[i];
		H = count_sum * X2Y1_temps[i] + count_sum * Y3_temps[i] - (X2_temps[i] + Y2_temps[i]) * Y1_temps[i];
		a = (H * D - E * G) / (C * G - D * D);
		b = (H * C - E * D) / (D * D - G * C);
		c = -(a * X1_temps[i] + b * Y1_temps[i] + X2_temps[i] + Y2_temps[i]) / count_sum;
		//
		circleresult_centerx[i] = a / (-2);
		circleresult_centery[i] = b / (-2);
		circleresult_radius[i] = sqrt(a * a + b * b - 4 * c) / 2;
	}



	for (i = 0; i < count_missing_permutations; i++) {
		circleresults[i].center.x = circleresult_centerx[i];
		circleresults[i].center.y = circleresult_centery[i];
		circleresults[i].radius = circleresult_radius[i];
		//
		float rms = 0;
		for (j = 0; j < count; j++) {
			rms += distancepointcircle_pow(pointsx[j], pointsy[j], circleresults[i]);
		}
		//
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			rms -= distancepointcircle_pow(pointsx[index], pointsy[index], circleresults[i]);
		}
		rmss[i] = rms;
	}




	delete[]  circleresult_centerx;
	delete[]  circleresult_centery;
	delete[]  circleresult_radius;
	//
	delete[]  X1_temps;
	delete[]  Y1_temps;
	delete[]  X2_temps;
	delete[]  Y2_temps;
	delete[]  X3_temps;
	delete[]  Y3_temps;
	delete[]  X1Y1_temps;
	delete[]  X1Y2_temps;
	delete[]  X2Y1_temps;
	//
	delete[] pointsx;
	delete[] pointsy;
	delete[] pointsxx;
	delete[] pointsyy;
	delete[] pointsxxx;
	delete[] pointsyyy;
	delete[] pointsxy;
	delete[] pointsxyy;
	delete[] pointsxxy;
	return;
}


void CCaliperGraphicsCircle::fitCircle2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
{
	int count_save_permutations = save_permutations.size();

	circleresults.resize(count_save_permutations);
	rmss.resize(count_save_permutations);

	if (count_save_permutations == 0) {
		return;
	}

	int count = points.size();
	int i, j;
	double X1_temp, Y1_temp, X2_temp, Y2_temp, X3_temp, Y3_temp, X1Y1_temp, X1Y2_temp, X2Y1_temp;
	double C, D, E, G, H, a, b, c, A, B, R;



	double* pointsx = new double[count];
	double* pointsy = new double[count];
	double* pointsxx = new double[count];
	double* pointsyy = new double[count];
	double* pointsxxx = new double[count];
	double* pointsyyy = new double[count];
	double* pointsxy = new double[count];
	double* pointsxyy = new double[count];
	double* pointsxxy = new double[count];

	double xtemp, ytemp;



	for (int i = 0; i < count; i++)
	{
		xtemp = points[i].x;
		ytemp = points[i].y;

		pointsx[i] = xtemp;
		pointsy[i] = ytemp;
		pointsxx[i] = xtemp * xtemp;
		pointsyy[i] = ytemp * ytemp;
		pointsxxx[i] = xtemp * xtemp* xtemp;
		pointsyyy[i] = ytemp * ytemp* ytemp;
		pointsxy[i] = xtemp * ytemp;
		pointsxyy[i] = xtemp * ytemp*ytemp;
		pointsxxy[i] = xtemp * xtemp*ytemp;
	}
	int count_save = save_permutations[0].size();
	int index;


	//
	double* X1_temps = new double[count_save_permutations];
	double* Y1_temps = new double[count_save_permutations];
	double* X2_temps = new double[count_save_permutations];
	double* Y2_temps = new double[count_save_permutations];
	double* X3_temps = new double[count_save_permutations];
	double* Y3_temps = new double[count_save_permutations];
	double* X1Y1_temps = new double[count_save_permutations];
	double* X1Y2_temps = new double[count_save_permutations];
	double* X2Y1_temps = new double[count_save_permutations];




	for (i = 0; i < count_save_permutations; i++) {
		X1_temp = 0;
		Y1_temp = 0;
		X2_temp = 0;
		Y2_temp = 0;
		X3_temp = 0;
		Y3_temp = 0;
		X1Y1_temp = 0;
		X1Y2_temp = 0;
		X2Y1_temp = 0;
		for (j = 0; j < count_save; j++) {
			index = save_permutations[i][j];
			//
			X1_temp += pointsx[index];
			Y1_temp += pointsy[index];
			X2_temp += pointsxx[index];
			Y2_temp += pointsyy[index];
			X3_temp += pointsxxx[index];
			Y3_temp += pointsyyy[index];
			X1Y1_temp += pointsxy[index];
			X1Y2_temp += pointsxyy[index];
			X2Y1_temp += pointsxxy[index];
		}
		X1_temps[i] = X1_temp;
		Y1_temps[i] = Y1_temp;
		X2_temps[i] = X2_temp;
		Y2_temps[i] = Y2_temp;
		X3_temps[i] = X3_temp;
		Y3_temps[i] = Y3_temp;
		X1Y1_temps[i] = X1Y1_temp;
		X1Y2_temps[i] = X1Y2_temp;
		X2Y1_temps[i] = X2Y1_temp;
	}


	//__m256 C_data = _mm256_set1_ps(count_save);
	//__m256 Fu1_data = _mm256_set1_ps(-1);
	//__m256 Fu2_data = _mm256_set1_ps(-2);
	//__m256 Four_data = _mm256_set1_ps(4);
	//__m256 Two_data = _mm256_set1_ps(2);
	//
	double* circleresult_centerx = new  double[count_save_permutations];
	double* circleresult_centery = new  double[count_save_permutations];
	double* circleresult_radius = new  double[count_save_permutations];
	//
	i = 0;
	//for (; i < count_save_permutations - 7; i += 8) {
	//	__m256 X1_temps_data = _mm256_load_ps(X1_temps + i);
	//	__m256 Y1_temps_data = _mm256_load_ps(Y1_temps + i);
	//	__m256 X2_temps_data = _mm256_load_ps(X2_temps + i);
	//	__m256 Y2_temps_data = _mm256_load_ps(Y2_temps + i);
	//	__m256 X3_temps_data = _mm256_load_ps(X3_temps + i);
	//	__m256 Y3_temps_data = _mm256_load_ps(Y3_temps + i);
	//	__m256 X1Y1_temps_data = _mm256_load_ps(X1Y1_temps + i);
	//	__m256 X1Y2_temps_data = _mm256_load_ps(X1Y2_temps + i);
	//	__m256 X2Y1_temps_data = _mm256_load_ps(X2Y1_temps + i);
	//	//
	//	__m256 C = _mm256_sub_ps(_mm256_mul_ps(C_data, X2_temps_data), _mm256_mul_ps(X1_temps_data, X1_temps_data));
	//	__m256 D = _mm256_sub_ps(_mm256_mul_ps(C_data, X1Y1_temps_data), _mm256_mul_ps(X1_temps_data, Y1_temps_data));
	//	__m256 E = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(C_data, X3_temps_data), _mm256_mul_ps(C_data, X1Y2_temps_data)), _mm256_mul_ps(_mm256_add_ps(X2_temps_data, Y2_temps_data), X1_temps_data));
	//	//
	//	__m256 G = _mm256_sub_ps(_mm256_mul_ps(C_data, Y2_temps_data), _mm256_mul_ps(Y1_temps_data, Y1_temps_data));
	//	__m256 H = _mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(C_data, X2Y1_temps_data), _mm256_mul_ps(C_data, Y3_temps_data)), _mm256_mul_ps(_mm256_add_ps(X2_temps_data, Y2_temps_data), Y1_temps_data));
	//	//
	//	__m256 a = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(H, D), _mm256_mul_ps(E, G)), _mm256_sub_ps(_mm256_mul_ps(C, G), _mm256_mul_ps(D, D)));
	//	__m256 b = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(H, C), _mm256_mul_ps(E, D)), _mm256_sub_ps(_mm256_mul_ps(D, D), _mm256_mul_ps(C, G)));
	//	__m256 c = _mm256_div_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(a, X1_temps_data), _mm256_mul_ps(b, Y1_temps_data)), _mm256_add_ps(X2_temps_data, Y2_temps_data)), _mm256_mul_ps(C_data, Fu1_data));
	//	//
	//	__m256 centerx_data = _mm256_div_ps(a, Fu2_data);
	//	__m256 centery_data = _mm256_div_ps(b, Fu2_data);
	//	__m256 radius_data = _mm256_div_ps(_mm256_sqrt_ps(_mm256_sub_ps(_mm256_add_ps(_mm256_mul_ps(a, a), _mm256_mul_ps(b, b)), _mm256_mul_ps(Four_data, c))), Two_data);
	//	//
	//	_mm256_storeu_ps(circleresult_centerx + i, centerx_data);
	//	_mm256_storeu_ps(circleresult_centery + i, centery_data);
	//	_mm256_storeu_ps(circleresult_radius + i, radius_data);
	//}
	for (; i < count_save_permutations; i++) {
		//
		C = count_save * X2_temps[i] - X1_temps[i] * X1_temps[i];
		D = count_save * X1Y1_temps[i] - X1_temps[i] * Y1_temps[i];
		E = count_save * X3_temps[i] + count_save * X1Y2_temps[i] - (X2_temps[i] + Y2_temps[i]) * X1_temps[i];
		G = count_save * Y2_temps[i] - Y1_temps[i] * Y1_temps[i];
		H = count_save * X2Y1_temps[i] + count_save * Y3_temps[i] - (X2_temps[i] + Y2_temps[i]) * Y1_temps[i];
		a = (H * D - E * G) / (C * G - D * D);
		b = (H * C - E * D) / (D * D - G * C);
		c = -(a * X1_temps[i] + b * Y1_temps[i] + X2_temps[i] + Y2_temps[i]) / count_save;
		//
		circleresult_centerx[i] = a / (-2);
		circleresult_centery[i] = b / (-2);
		circleresult_radius[i] = sqrt(a * a + b * b - 4 * c) / 2;
	}



	for (i = 0; i < count_save_permutations; i++) {
		circleresults[i].center.x = circleresult_centerx[i];
		circleresults[i].center.y = circleresult_centery[i];
		circleresults[i].radius = circleresult_radius[i];
		//
		float rms = 0;
		for (j = 0; j < count; j++) {
			rms += distancepointcircle_pow(pointsx[j], pointsy[j], circleresults[i]);
		}
		//
		for (j = 0; j < count_save; j++) {
			index = save_permutations[i][j];
			rms -= distancepointcircle_pow(pointsx[index], pointsy[index], circleresults[i]);
		}
		rmss[i] = rms;
	}




	delete[]  circleresult_centerx;
	delete[]  circleresult_centery;
	delete[]  circleresult_radius;
	//
	delete[]  X1_temps;
	delete[]  Y1_temps;
	delete[]  X2_temps;
	delete[]  Y2_temps;
	delete[]  X3_temps;
	delete[]  Y3_temps;
	delete[]  X1Y1_temps;
	delete[]  X1Y2_temps;
	delete[]  X2Y1_temps;
	//
	delete[] pointsx;
	delete[] pointsy;
	delete[] pointsxx;
	delete[] pointsyy;
	delete[] pointsxxx;
	delete[] pointsyyy;
	delete[] pointsxy;
	delete[] pointsxyy;
	delete[] pointsxxy;
	return;
}



bool CCaliperGraphicsCircle::MissingPointsCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	pointsused.clear();
	circle.center = cv::Point2f(-1, -1);
	circle.radius = -1;
//	//
	if (pointsnum - m_nMissingPoints >= 3) {
		//
		if (m_nMissingPoints < pointsnum / 2) {                  //
			//【1】保留的点较多

			std::vector<int> current;
			vector<vector<int>> missing_permutations;
			bool flag;
			generateCombinations_forces(pointsnum, m_nMissingPoints, current, missing_permutations, 0, 10000);
			if (missing_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true) {
				generateCombinations(pointsnum, m_nMissingPoints, current, missing_permutations,1);
				//
				vector<float> rmss;
				vector<InsCircle> circles;
				//计算所有可能取点组合的rms
				this->fitCircle2D_wods_except(points, missing_permutations, circles, rmss);
				//取rms最小的组合
				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
				circle = circles[index];
				pointsused = points;
				//
				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
				for (int index0 : missing_permutations[index]) {
					if (index0 >= 0 && index0 < pointsused.size()) {
						pointsused.erase(pointsused.begin() + index0);
					}
				}
				return true;
			}
			else {
				if (m_nMissingPoints < 4) {
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
								break;
							}
						}
						if (j == ExceptPoints.size()) {
							pointsusedtemp.push_back(points[i]);
						}
					}
					//
					InsCircle circleresulttemp;
					this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
					//
					vector<double> distancesexcept;
					for (int a = 0; a < points.size(); a++) {
						distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
					}
					//
					pointsusedtemp.clear();
					//
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
						pointsusedtemp.push_back(points[indexesadd[a]]);
					}
					pointsused = pointsusedtemp;
					this->LeastSquareCircleFilter(pointsused, circle);
					return true;
				}
				else {
					current.clear();
					missing_permutations.clear();
					generateCombinations_forces(pointsnum, 3, current, missing_permutations, 0, 10000);
					if (missing_permutations.size() >= 10000) {
						flag = false;
					}
					else {
						flag = true;
					}
					//
					if (flag == true) {
						std::vector<int> current;
						vector<vector<int>> missing_permutations;
						//计算丢失四个点时的最优拟合结果
						generateCombinations(pointsnum, 4, current, missing_permutations,1);
						vector<float> rmss;
						vector<InsCircle> circles;
						this->fitCircle2D_wods_except(points, missing_permutations, circles, rmss);
						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
						InsCircle circle_temp = circles[index];
						vector<cv::Point2d> pointsused_temp = points;
						std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
						for (int index0 : missing_permutations[index]) {
							if (index0 >= 0 && index0 < pointsused_temp.size()) {
								pointsused_temp.erase(pointsused_temp.begin() + index0);
							}
						}
						//计算pointsused_temp到circle_temp的距离，对距离做从大到小排序
						std::vector<std::pair<int, float>> distances_temp;
						for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
							distances_temp.push_back(std::make_pair(index0, distancepointcircle_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, circle_temp)));
						}
						std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
							return left.second > right.second;
						});
						//去除排序前this->m_nMissingPoints-4的点
						vector<int> eraseindexes;
						for (int index0 = 0; index0 < m_nMissingPoints - 4; index0++) {
							eraseindexes.push_back(distances_temp[index0].first);
						}
						std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
						for (int index0 : eraseindexes) {
							if (index0 >= 0 && index0 < pointsused_temp.size()) {
								pointsused_temp.erase(pointsused_temp.begin() + index0);
							}
						}
						//
						cv::Point2d center__;
						this->FitCircleWithLeastSquare(pointsused_temp, center__, circle.radius);
						circle.center.x = center__.x;
						circle.center.y = center__.y;
						pointsused = pointsused_temp;
						return true;
					}
					else {
						//【特殊处理】
						//【特殊处理，先ransac再丢点】
						vector<cv::Point2d> ExceptPoints;
						this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
						//
						vector<cv::Point2d> pointsusedtemp;
						for (int i = 0; i < points.size(); i++) {
							int j = 0;
							for (; j < ExceptPoints.size(); j++) {
								if (distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
									break;
								}
							}
							if (j == ExceptPoints.size()) {
								pointsusedtemp.push_back(points[i]);
							}
						}
						//
						InsCircle circleresulttemp;
						this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
						//
						vector<double> distancesexcept;
						for (int a = 0; a < points.size(); a++) {
							distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
						}
						//
						pointsusedtemp.clear();
						//
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
							pointsusedtemp.push_back(points[indexesadd[a]]);
						}
						pointsused = pointsusedtemp;
						this->LeastSquareCircleFilter(pointsused, circle);
						return true;
					}
				}
			}
			return false;
		}
		else {
			//【2】丢掉的点较多
			std::vector<int> current;
			vector<vector<int>> save_permutations;
			bool flag;
			//
			generateCombinations_forces(pointsnum, pointsnum - m_nMissingPoints, current, save_permutations, 0, 10000);
			if (save_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true) {
				generateCombinations(pointsnum, pointsnum - m_nMissingPoints, current, save_permutations,1);
				//
				vector<float> rmss;
				vector<InsCircle> circles;
				//计算所有可能取点组合的rms
				this->fitCircle2D_wods_save(points, save_permutations, circles, rmss);
				//取rms最小的组合
				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
				circle = circles[index];
				pointsused = {};
				//
				for (int index0 : save_permutations[index]) {
					pointsused.push_back(points[index0]);
				}
				return true;
			}
			else {
				if (pointsnum - m_nMissingPoints < 4) {
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
								break;
							}
						}
						if (j == ExceptPoints.size()) {
							pointsusedtemp.push_back(points[i]);
						}
					}
					//
					InsCircle circleresulttemp;
					this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
					//
					vector<double> distancesexcept;
					for (int a = 0; a < points.size(); a++) {
						distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
					}
					//
					pointsusedtemp.clear();
					//
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
						pointsusedtemp.push_back(points[indexesadd[a]]);
					}
					pointsused = pointsusedtemp;
					this->LeastSquareCircleFilter(pointsused, circle);
					return true;
				}
				else {
					current.clear();
					save_permutations.clear();
					generateCombinations_forces(pointsnum, 3, current, save_permutations, 0, 10000);
					if (save_permutations.size() >= 10000) {
						flag = false;
					}
					else {
						flag = true;
					}
					//
					if (flag == true) {
						std::vector<int> current;
						vector<vector<int>> save_permutations;
						generateCombinations(pointsnum, 3, current, save_permutations,1);
						vector<float> rmss;
						vector<InsCircle> circles;
						this->fitCircle2D_wods_save(points, save_permutations, circles, rmss);
						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
						InsCircle circle_temp = circles[index];
						vector<cv::Point2d> pointsused_temp = {};
						for (int index0 : save_permutations[index]) {
							pointsused_temp.push_back(points[index0]);
						}
						//获取未选中的点集
						vector<cv::Point2d> pointsnotused_temp = points;
						std::sort(save_permutations[index].begin(), save_permutations[index].end(), std::greater<int>());
						for (int index0 : save_permutations[index]) {
							if (index0 >= 0 && index0 < pointsnotused_temp.size()) {
								pointsnotused_temp.erase(pointsnotused_temp.begin() + index0);
							}
						}
						//[2]逐个加点，每次加入距离line_temp最近的点再继续迭代
						for (int i = 0; i < pointsnum - m_nMissingPoints - 4; i++) {
							//计算pointsnotused_temp到line_temp的距离，对距离做从小到大排序
							std::vector<std::pair<int, float>> distances_temp;
							for (int index0 = 0; index0 < pointsnotused_temp.size(); index0++) {
								distances_temp.push_back(std::make_pair(index0, distancepointcircle_pow(pointsnotused_temp[index0].x, pointsnotused_temp[index0].y, circle_temp)));
							}
							std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
								return left.second < right.second;
							});
							//pointsnotused_temp去除排序第一的点,pointsused_temp添加该点
							pointsused_temp.push_back(pointsnotused_temp[distances_temp[0].first]);
							pointsnotused_temp.erase(pointsnotused_temp.begin() + distances_temp[0].first);
							this->LeastSquareCircleFilter(pointsused_temp, circle_temp);
						}
						//
						this->LeastSquareCircleFilter(pointsused_temp, circle);
						pointsused = pointsused_temp;
						return true;
					}
					else {
						//【特殊处理】
						vector<cv::Point2d> ExceptPoints;
						this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
						//
						vector<cv::Point2d> pointsusedtemp;
						for (int i = 0; i < points.size(); i++) {
							int j = 0;
							for (; j < ExceptPoints.size(); j++) {
								if (distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
									break;
								}
							}
							if (j == ExceptPoints.size()) {
								pointsusedtemp.push_back(points[i]);
							}
						}
						//
						InsCircle circleresulttemp;
						this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
						//
						vector<double> distancesexcept;
						for (int a = 0; a < points.size(); a++) {
							distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
						}
						//
						pointsusedtemp.clear();
						//
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
							pointsusedtemp.push_back(points[indexesadd[a]]);
						}
						pointsused = pointsusedtemp;
						this->LeastSquareCircleFilter(pointsused, circle);
						return true;
					}
				}
			}
			return false;
		}
	
	}
	return false;

}













bool CCaliperGraphicsCircle::LeastSquareCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle) {
	cv::Point2d center(-1, -1);
	double radius = -1;
	FitCircleWithLeastSquare(points, center, radius);
	//
	circle.center = center;
	circle.radius = radius;

	if (radius < 0) {
		return false;
	}
	else {
		return true;
	}
}