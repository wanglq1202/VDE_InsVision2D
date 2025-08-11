#include"pch.h"
#include "FittingCircle.h"
#include "Generic.h"

//【1】
FittingCircle::FittingCircle()
{
	m_dSigma = 1.0;
	m_nMaxiterations = 1000;
	m_nMissingPoints = -1;
	m_nFittingType = 0;
	//
	m_dRadiusReference = 1;
}


FittingCircle::FittingCircle(ParamNamesFittingCircle param)
{
	m_dSigma = param.Sigma_FittingCircle;
	m_nMaxiterations = param.Maxiterations_FittingCircle;
	m_nMissingPoints = param.MissingPoints_FittingCircle;
	m_nFittingType = param.FittingType_FittingCircle;
	//
	m_dRadiusReference = param.RadiusReference;
}


double FittingCircle::distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}





//【2】
void FittingCircle::FitCircleWithHype(vector<cv::Point2d> pdPoints, cv::Point2d& pdCenter, double& dRadius)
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




//【4】
void FittingCircle::RansacCircleFiler(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints, double sigma, int Maxiterations)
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
		cv::Point2d p1(0, 0), p2(0, 0), p3(0, 0);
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


vector<double> FittingCircle::binaryEquationGetkb(double x1, double y1, double x2, double y2) {
	double k = (y1 - y2) / (x1 - x2);
	double b = (x1 * y2 - x2 * y1) / (x1 - x2);
	return{ k,b };
}

vector<double> FittingCircle::quadEquationGetx(double a, double  b, double  c) {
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

bool FittingCircle::pointOnLineSegment(double x1, double y1, double x2, double y2, double x, double y) {
	//// 判断点是否在线段的端点上
	//if ((x == x1 && y == y1) || (x == x2 && y == y2)) {
	//	return true;
	//}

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

bool FittingCircle::onsegment(cv::Point2f Q, InsLine L)
{
	cv::Point2d end = L.getEnd();
	return pointOnLineSegment(L.start.x, L.start.y, end.x, end.y, Q.x, Q.y);
}

bool FittingCircle::IntersectLineCircleTool(InsLine line, InsCircle circle, vector<cv::Point2d>& pointsintersection) {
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
bool FittingCircle::IntersectSegmentCircleTool(InsLine segment, InsCircle circle, vector<cv::Point2d>& pointsintersection) {

	pointsintersection.clear();
	//
	vector<cv::Point2d> points;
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



double FittingCircle::DistancePointCircleTool(cv::Point2d Point, InsCircle circle) {

	double dist = distance_pp(Point, circle.center);
	if (dist - circle.radius < -0.001) {
		//点在圆内
		return circle.radius - dist;
	}
	else if (abs(dist - circle.radius) < 0.001) {
		//点在圆上
		return 0;

	}
	else {
		//
		return dist - circle.radius;
		
	}
	return -1;
}

//【5】
bool FittingCircle::fiterror() {
	for (int i = 0; i < PointsInput.size(); i++) {
		IfOnCircleresult[i] = 0;
		Distances.push_back(-1);
	}
	//
	RMS = -1;
	return false;
}






void FittingCircle::fun_h1(double a, double b, double R, const std::vector<double>& U, int N, double& y, double& dy_da, double& dy_db) {
	double Ux = U[0], Uy = U[1], Uxx = U[2], Uyy = U[3], Uxy = U[4];
	double Uxxx = U[5], Uyyy = U[6], Uxxy = U[7], Uxyy = U[8];

	y = -Uxxx - Uxyy + 3 * a * Uxx + a * Uyy + 2 * b * Uxy + (R * R - 3 * a * a - b * b) * Ux - 2 * a * b * Uy + N * a * a * a + N * a * b * b - N * a * R * R;
	dy_da = 3 * Uxx + Uyy - 6 * a * Ux - 2 * b * Uy + 3 * N * a * a + N * b * b - N * R * R;
	dy_db = 2 * Uxy - 2 * b * Ux - 2 * a * Uy + 2 * N * a * b;
}

void FittingCircle::fun_h2(double a, double b, double R, const std::vector<double>& U, int N, double& y, double& dy_da, double& dy_db) {
	double Ux = U[0], Uy = U[1], Uxx = U[2], Uyy = U[3], Uxy = U[4];
	double Uxxx = U[5], Uyyy = U[6], Uxxy = U[7], Uxyy = U[8];

	y = -Uyyy - Uxxy + b * Uxx + 3 * b * Uyy + 2 * a * Uxy - 2 * a * b * Ux + (R * R - 3 * b * b - a * a) * Uy + N * a * a * b + N * b * b * b - N * b * R * R;
	dy_da = 2 * Uxy - 2 * b * Ux - 2 * a * Uy + 2 * N * a * b;
	dy_db = Uxx + 3 * Uyy - 2 * a * Ux - 6 * b * Uy + N * a * a + 3 * N * b * b - N * R * R;
}


bool FittingCircle::FitCircleWithReference(vector<cv::Point2d> pdPoints, double& dRadiusReference, int iterNum, double ruslutErrorMax, cv::Point2d& pdCenter) {
	///最小二乘法
	InsCircle circleresultmissing;
	//
	vector<cv::Point2d> temp;
	this->m_nMissingPoints = 0;
	bool flag = this->MissingPointsCircleFilter(pdPoints, circleresultmissing, temp);
	if (!flag) {
		circleresult.center = cv::Point2d(-1, -1);
		pdCenter = cv::Point2d(-1, -1);
		return false;
	}

	////测试代码
	//pdCenter = circleresultmissing.center;
	//dRadiusReference = circleresultmissing.radius;
	//return true;



	// 计算 U 值
	double Ux = 0, Uy = 0, Uxx = 0, Uyy = 0, Uxy = 0, Uxxx = 0, Uyyy = 0, Uxxy = 0, Uxyy = 0;
	for (const auto& p : pdPoints) {
		Ux += p.x;
		Uy += p.y;
		Uxx += p.x * p.x;
		Uyy += p.y * p.y;
		Uxy += p.x * p.y;
		Uxxx += p.x * p.x * p.x;
		Uyyy += p.y * p.y * p.y;
		Uxxy += p.x * p.x * p.y;
		Uxyy += p.x * p.y * p.y;
	}
	int N = pdPoints.size();
	std::vector<double> U = { Ux, Uy, Uxx, Uyy, Uxy, Uxxx, Uyyy, Uxxy, Uxyy };

	// 牛顿迭代法求解固定半径圆心坐标
	double a0 = circleresultmissing.center.x, b0 = circleresultmissing.center.y;
	double a_newton = 0, b_newton = 0;
	//
	int i = 0;
	for (; i < iterNum; ++i) {
		double h1, dh1_da, dh1_db, h2, dh2_da, dh2_db;
		fun_h1(a0, b0, dRadiusReference, U, N, h1, dh1_da, dh1_db);
		fun_h2(a0, b0, dRadiusReference, U, N, h2, dh2_da, dh2_db);

		double C[2][2] = { {dh1_da, dh1_db}, {dh2_da, dh2_db} };
		double D[2] = { h1 - dh1_da * a0 - dh1_db * b0, h2 - dh2_da * a0 - dh2_db * b0 };

		double det = C[0][0] * C[1][1] - C[0][1] * C[1][0];
		if (det != 0) {
			a_newton = -(C[1][1] * D[0] - C[0][1] * D[1]) / det;
			b_newton = -(C[0][0] * D[1] - C[1][0] * D[0]) / det;
		}

		if (std::abs(a_newton - a0) + std::abs(b_newton - b0) < ruslutErrorMax) {
			break;
		}
		a0 = a_newton;
		b0 = b_newton;
	}
	//
	pdCenter.x = a0;
	pdCenter.y = b0;
	//
	return true;
}







bool FittingCircle::run() {
	int nSize = PointsInput.size() - 1;
	circleresult.center = cv::Point2d(-1, -1);
	circleresult.radius = -1;
	vector<cv::Point2d> vpdExceptPoints;
	vector<cv::Point2d> PointsFitting;
	PointsFitting.insert(PointsFitting.end(), PointsInput.begin(), PointsInput.end());
	//
	IfOnCircleresult.clear();
	for (int i = 0; i < PointsInput.size(); i++) {
		IfOnCircleresult.push_back(0);
	}
	//
	if (nSize >= 0) {
		if (this->m_nFittingType == 0) {
			//采用丢失点数拟合
			vector<cv::Point2d> pointsused;
			bool fitflag = this->MissingPointsCircleFilter(PointsInput, circleresult, pointsused);
			//
			if (fitflag==true) {
				for (int i = 0; i < PointsInput.size(); i++) {
					for (cv::Point2d& point : pointsused) {
						if (distance_pp(point, PointsInput[i]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}
			else {
				return fiterror();
			}
		}
		else if (this->m_nFittingType == 1) {
			//采用丢失点数拟合(强制拟合一个圆)
			vector<cv::Point2d> pointsused;
			bool fitflag = this->MissingPointsCircleFilter_ForceSave3Points(PointsInput, circleresult, pointsused);
			//
			if (fitflag == true) {
				for (int i = 0; i < PointsInput.size(); i++) {
					for (cv::Point2d& point : pointsused) {
						if (distance_pp(point, PointsInput[i]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}
			else {
				return fiterror();
			}
		}
		else if (this->m_nFittingType == 2) {
			RansacCircleFiler(PointsInput, vpdExceptPoints, m_dSigma, m_nMaxiterations);             //sigma,最大迭代次数
			//移出离群点
			for (cv::Point2d point : vpdExceptPoints) {
				for (int i = 0; i < nSize + 1; i++) {
					if (point == PointsFitting[i]) {
						PointsFitting.erase(PointsFitting.begin() + i);
						break;
					}
				}
			}
			//判断哪些点参与了拟合
			for (int i = 0; i < PointsInput.size(); i++) {
				for (cv::Point2d& point : PointsFitting) {
					if (distance_pp(point, PointsInput[i]) < 0.1) {
						IfOnCircleresult[i] = 1;
					}
				}
			}
			//
			FitCircleWithLeastSquare(PointsFitting, circleresult.center, circleresult.radius);

		}
		else if (this->m_nFittingType == 3) {
			bool fitflag = this->FitCircleWithReference(PointsInput,this->m_dRadiusReference, this->m_nMaxiterations, 1e-10, circleresult.center);
				if (fitflag == true) {
					circleresult.radius = this->m_dRadiusReference;
					//
					for (int i = 0; i < PointsInput.size(); i++) {
						IfOnCircleresult[i] = 1;
					}
				}
				else {
					return fiterror();
				}
		}
		//
		if (abs(circleresult.radius-(-1)) < 1e-6) {
			return fiterror();
		}
		//【3】开始计算拟合误差
		Distances.clear();
		RMS = 0;
		for (int i = 0; i < PointsInput.size(); i++) {
			//if (IfOnCircleresult[i] != 0) {
			//	Distances.push_back(DistancePointCircleTool(PointsInput[i], circleresult));
			//}
			//else {
			//	Distances.push_back(-1);
			//}
			Distances.push_back(DistancePointCircleTool(PointsInput[i], circleresult));
		}
		//
		double RMSPOW = 0;
		double RMSNum = 0;
		for (int i = 0; i < Distances.size(); i++) {
			if (Distances[i] > -0.5) {
				RMSNum++;
				RMSPOW += Distances[i] * Distances[i];
			}
		}
		RMS = sqrt(RMSPOW / RMSNum);
	}
	return true;
}







//【4】参数设置
bool FittingCircle::SetParameters(vector<cv::Point2d> points, ParamNamesFittingCircle param)
{
	m_dSigma = param.Sigma_FittingCircle;
	m_nMaxiterations = param.Maxiterations_FittingCircle;
	m_nMissingPoints = param.MissingPoints_FittingCircle;
	m_nFittingType = param.FittingType_FittingCircle;
	//
	m_dRadiusReference = param.RadiusReference;
	//
	PointsInput.clear();
	PointsInput.insert(PointsInput.end(), points.begin(), points.end());
	//
	return true;
}





//static double distancepointcircle_pow(double x, double y, InsCircle circle) {
//	float circlex = circle.center.x;
//	float circley = circle.center.y;
//	float circler = circle.radius;
//
//
//	double dist = sqrt(pow(x - circlex, 2) + pow(y - circley, 2));
//
//	//
//	if (dist - circler < -Accurateness) {
//		//点在圆内
//		return pow(circler - dist, 2);
//	}
//	else if (abs(dist - circler) < Accurateness) {
//		//点在圆上
//		return 0;
//
//	}
//	else {
//
//		float linestartx = circlex;
//		float linestarty = circley;
//		float lineendx = x;
//		float lineendy = y;
//
//		if (fabs(linestartx - lineendx) > 1e-6) {
//			//普通直线
//			double k = (linestarty - lineendy) / (linestartx - lineendx);
//			double b = (linestartx * lineendy - lineendx * linestarty) / (linestartx - lineendx);
//
//			double aX = 1 + k * k;
//			double bX = 2 * k * (b - circley) - 2 * circlex;
//			double cX = circlex * circlex + (b - circley) * (b - circley) - circler * circler;
//
//			double xArr, y;
//			double result = pow(bX, 2) - 4 * aX * cX;
//			if (result > 0) {
//				xArr = (-bX + sqrt(result)) / (2 * aX);
//				y = k * xArr + b;
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
//					return pow(dist - circler, 2);
//				}
//
//				xArr = (-bX - sqrt(result)) / (2 * aX);
//				y = k * xArr + b;
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
//					return pow(dist - circler, 2);
//				}
//
//			}
//			else if (result == 0) {
//				xArr = -bX / (2 * aX);
//				y = k * xArr + b;
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, xArr, y)) {
//					return pow(dist - circler, 2);
//				}
//			}
//			else {
//				return MaxDouble;
//			}
//		}
//		else {
//			//平行于y轴的直线
//			if (linestartx > circlex + circler || linestartx < circlex - circler) {
//				//无交点
//				return MaxDouble;
//			}
//			else if (linestartx == circlex + circler || linestartx == circlex - circler) {
//				//一个交点
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley)) {
//					return pow(dist - circler, 2);
//				}
//			}
//			else {
//				//两个交点
//				double d = sqrt(circler*circler - (linestartx - circlex)*(linestartx - circlex));
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley + d)) {
//					return pow(dist - circler, 2);
//				}
//				if (pointOnLineSegment(linestartx, linestarty, lineendx, lineendy, linestartx, circley - d)) {
//					return pow(dist - circler, 2);
//				}
//			}
//		}
//	}
//	return -1;
//}




double FittingCircle::distancepointcircle_pow(double x, double y, InsCircle circle) {
	return pow(sqrt(pow(x - circle.center.x, 2) + pow(y - circle.center.y, 2)) - circle.radius, 2);
}






bool FittingCircle::MissingPointsCircleFilter_ForceSave3Points(const vector<cv::Point2d>& points, InsCircle& circle, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	this->m_nMissingPoints = min(pointsnum - 3, this->m_nMissingPoints);
	return this->MissingPointsCircleFilter(points, circle, pointsused);
}






//bool FittingCircle::MissingPointsCircleFilter(const vector<Point2f>& points, InsCircle& circle, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - this->m_nMissingPoints >= 3) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//		//
//		vector<double> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < missing_permutations.size(); i++) {
//			vector<Point2f> pointsfittingtemp = points;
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
//				rmstemp += pow(insmathobject.DistancePointCircle(pointsfittingtemp[k].x, pointsfittingtemp[k].y, circletemp, ptemp, ptemp),2);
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


//稳定版本

//bool FittingCircle::MissingPointsCircleFilter(const vector<Point2f>& points, InsCircle& circle, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - this->m_nMissingPoints >= 3) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//		//
//		vector<float> rmss;
//		vector<InsCircle> circles;
//		//计算所有可能取点组合的rms
//		this->fitCircle2D_wods(points, missing_permutations,  circles, rmss);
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



//bool FittingCircle::MissingPointsCircleFilter(const vector<Point2f>& points, InsCircle& circle, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	circle.center = cv::Point2f(-1, -1);
//	circle.radius = -1;
//	//
//	if (pointsnum - this->m_nMissingPoints >= 3) {
//		if (this->m_nMissingPoints < 4) {
//			vector<vector<int>> missing_permutations;
//			std::vector<int> current;
//			generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//			//
//			vector<float> rmss;
//			vector<InsCircle> circles;
//			//计算所有可能取点组合的rms
//			this->fitCircle2D_wods(points, missing_permutations, circles, rmss);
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
//			this->fitCircle2D_wods(points, missing_permutations, circles, rmss);
//			int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//			InsCircle circle_temp = circles[index];
//			vector<Point2f> pointsused_temp = points;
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
//			for (int index0 = 0; index0 < this->m_nMissingPoints - 4; index0++) {
//				eraseindexes.push_back(distances_temp[index0].first);
//			}
//			std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
//			for (int index0 : eraseindexes) {
//				if (index0 >= 0 && index0 < pointsused_temp.size()) {
//					pointsused_temp.erase(pointsused_temp.begin() + index0);
//				}
//			}
//			//
//			cv::Point2f center__;
//			this->FitCircleWithLeastSquare(pointsused_temp, center__,circle.radius);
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


void FittingCircle::generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations) {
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

void FittingCircle::generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start) {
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



bool FittingCircle::MissingPointsCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	circle.center = cv::Point2d(-1, -1);
	circle.radius = -1;
	//
	if (pointsnum - this->m_nMissingPoints >= 3) {
		if (this->m_nMissingPoints < pointsnum / 2) {                  //
			//【1】保留的点较多

			std::vector<int> current;
			vector<vector<int>> missing_permutations;
			bool flag;
			generateCombinations_forces(pointsnum, this->m_nMissingPoints, current, missing_permutations, 0, 10000);
			if (missing_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true) {
				generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations,1);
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
				if (this->m_nMissingPoints < 4) {
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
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
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					//
					pointsusedtemp.clear();
					//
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
						for (int index0 = 0; index0 < this->m_nMissingPoints - 4; index0++) {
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
								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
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
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						//
						pointsusedtemp.clear();
						//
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
			generateCombinations_forces(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations, 0, 10000);
			if (save_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true) {
				generateCombinations(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations,1);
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
				if (pointsnum - this->m_nMissingPoints < 4) {
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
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
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					//
					pointsusedtemp.clear();
					//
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
						for (int i = 0; i < pointsnum - this->m_nMissingPoints - 4; i++) {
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
								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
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
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						//
						pointsusedtemp.clear();
						//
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













//【原始版本】

//void FittingCircle::fitCircle2D_wods_except(const std::vector<Point2f>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
//{
//	int count_missing_permutations = missing_permutations.size();
//
//
//	circleresults.resize(count_missing_permutations);
//	rmss.resize(count_missing_permutations);
//
//	if (count_missing_permutations == 0) {
//		return;
//	}
//
//	int count = points.size();
//	int i, j;
//	double X1 = 0.0, Y1 = 0.0, X2 = 0.0, Y2 = 0.0, X3 = 0.0, Y3 = 0.0, X1Y1 = 0.0, X1Y2 = 0.0, X2Y1 = 0.0;
//	double X1_temp, Y1_temp, X2_temp, Y2_temp, X3_temp, Y3_temp, X1Y1_temp, X1Y2_temp, X2Y1_temp;
//	double C, D, E, G, H, a, b, c, A, B, R;
//
//	for (int i=0;i<count;i++)
//	{
//		X1 += points[i].x;
//		Y1 += points[i].y;
//		X2 += points[i].x * points[i].x;
//		Y2 += points[i].y * points[i].y;
//		X3 += points[i].x * points[i].x * points[i].x;
//		Y3 += points[i].y * points[i].y * points[i].y;
//		X1Y1 += points[i].x * points[i].y;
//		X1Y2 += points[i].x * points[i].y * points[i].y;
//		X2Y1 += points[i].x * points[i].x * points[i].y;
//	}
//	int count_missing = missing_permutations[0].size();
//	int count_sum = count - count_missing;
//	int index;
//
//
//	//
//	for (i = 0; i < count_missing_permutations; i++) {
//		X1_temp = X1;
//		Y1_temp = Y1;
//		X2_temp = X2;
//		Y2_temp = Y2;
//		X3_temp = X3;
//		Y3_temp = Y3;
//		X1Y1_temp = X1Y1;
//		X1Y2_temp = X1Y2;
//		X2Y1_temp = X2Y1;
//		for (j = 0; j < count_missing; j++) {
//			index = missing_permutations[i][j];
//			//
//			X1_temp -= points[index].x;
//			Y1_temp -= points[index].y;
//			X2_temp -= points[index].x * points[index].x;
//			Y2_temp -= points[index].y * points[index].y;
//			X3_temp -= points[index].x * points[index].x * points[index].x;
//			Y3_temp -= points[index].y * points[index].y * points[index].y;
//			X1Y1_temp -= points[index].x * points[index].y;
//			X1Y2_temp -= points[index].x * points[index].y * points[index].y;
//			X2Y1_temp -= points[index].x * points[index].x * points[index].y;
//		}
//		//
//		C = count_sum * X2_temp - X1_temp * X1_temp;
//		D = count_sum * X1Y1_temp - X1_temp * Y1_temp;
//		E = count_sum * X3_temp + count_sum * X1Y2_temp - (X2_temp + Y2_temp) * X1_temp;
//		G = count_sum * Y2_temp - Y1_temp * Y1_temp;
//		H = count_sum * X2Y1_temp + count_sum * Y3_temp - (X2_temp + Y2_temp) * Y1_temp;
//		a = (H * D - E * G) / (C * G - D * D);
//		b = (H * C - E * D) / (D * D - G * C);
//		c = -(a * X1_temp + b * Y1_temp + X2_temp + Y2_temp) / count_sum;
//		A = a / (-2);
//		B = b / (-2);
//		R = double(sqrt(a * a + b * b - 4 * c) / 2);
//
//		//
//		circleresults[i].center.x = A;
//		circleresults[i].center.y = B;
//		circleresults[i].radius = R;
//		//
//		float rms = 0;
//		for (j = 0; j < count; j++) {
//			rms+= distancepointcircle_pow(points[j].x, points[j].y, circleresults[i]);
//			//rms += pow(DistancePointCircleTool(points[j], circleresults[i]),2);
//		}
//		//
//		for (j = 0; j < count_missing; j++) {
//			index = missing_permutations[i][j];
//			rms -= distancepointcircle_pow(points[index].x, points[index].y, circleresults[i]);
//			//rms -= pow(DistancePointCircleTool(points[index], circleresults[i]),2);
//		}
//		rmss[i] = rms;
//	}
//	return;
//}
//


//【加速版本1】

//void FittingCircle::fitCircle2D_wods(const std::vector<Point2f>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
//{
//	int count_missing_permutations = missing_permutations.size();
//
//
//	circleresults.resize(count_missing_permutations);
//	rmss.resize(count_missing_permutations);
//
//	if (count_missing_permutations == 0) {
//		return;
//	}
//
//	int count = points.size();
//	int i, j;
//	double X1 = 0.0, Y1 = 0.0, X2 = 0.0, Y2 = 0.0, X3 = 0.0, Y3 = 0.0, X1Y1 = 0.0, X1Y2 = 0.0, X2Y1 = 0.0;
//	double X1_temp, Y1_temp, X2_temp, Y2_temp, X3_temp, Y3_temp, X1Y1_temp, X1Y2_temp, X2Y1_temp;
//	double C, D, E, G, H, a, b, c, A, B, R;
//
//
//
//	double* pointsx = new double[count];
//	double* pointsy = new double[count];
//	double* pointsxx = new double[count];
//	double* pointsyy = new double[count];
//	double* pointsxxx = new double[count];
//	double* pointsyyy = new double[count];
//	double* pointsxy = new double[count];
//	double* pointsxyy = new double[count];
//	double* pointsxxy = new double[count];
//
//	double xtemp, ytemp;
//
//
//
//	for (int i = 0; i < count; i++)
//	{
//		xtemp = points[i].x;
//		ytemp = points[i].y;
//
//		pointsx[i] = xtemp;
//		pointsy[i] = ytemp;
//		pointsxx[i] = xtemp * xtemp;
//		pointsyy[i] = ytemp * ytemp;
//		pointsxxx[i] = xtemp * xtemp* xtemp;
//		pointsyyy[i] = ytemp * ytemp* ytemp;
//		pointsxy[i] = xtemp * ytemp;
//		pointsxyy[i] = xtemp * ytemp*ytemp;
//		pointsxxy[i] = xtemp * xtemp*ytemp;
//
//		X1 += xtemp;
//		Y1 += ytemp;
//		X2 += pointsxx[i];
//		Y2 += pointsyy[i];
//		X3 += pointsxxx[i];
//		Y3 += pointsyyy[i];
//		X1Y1 += pointsxy[i];
//		X1Y2 += pointsxyy[i];
//		X2Y1 += pointsxxy[i];
//	}
//	int count_missing = missing_permutations[0].size();
//	int count_sum = count - count_missing;
//	int index;
//
//
//	//
//	for (i = 0; i < count_missing_permutations; i++) {
//		X1_temp = X1;
//		Y1_temp = Y1;
//		X2_temp = X2;
//		Y2_temp = Y2;
//		X3_temp = X3;
//		Y3_temp = Y3;
//		X1Y1_temp = X1Y1;
//		X1Y2_temp = X1Y2;
//		X2Y1_temp = X2Y1;
//		for (j = 0; j < count_missing; j++) {
//			index = missing_permutations[i][j];
//			//
//			X1_temp -= pointsx[index];
//			Y1_temp -= pointsy[index];
//			X2_temp -= pointsxx[index];
//			Y2_temp -= pointsyy[index];
//			X3_temp -= pointsxxx[index];
//			Y3_temp -= pointsyyy[index];
//			X1Y1_temp -= pointsxy[index];
//			X1Y2_temp -= pointsxyy[index];
//			X2Y1_temp -= pointsxxy[index];
//		}
//		//
//		C = count_sum * X2_temp - X1_temp * X1_temp;
//		D = count_sum * X1Y1_temp - X1_temp * Y1_temp;
//		E = count_sum * X3_temp + count_sum * X1Y2_temp - (X2_temp + Y2_temp) * X1_temp;
//		G = count_sum * Y2_temp - Y1_temp * Y1_temp;
//		H = count_sum * X2Y1_temp + count_sum * Y3_temp - (X2_temp + Y2_temp) * Y1_temp;
//		a = (H * D - E * G) / (C * G - D * D);
//		b = (H * C - E * D) / (D * D - G * C);
//		c = -(a * X1_temp + b * Y1_temp + X2_temp + Y2_temp) / count_sum;
//
//		//
//		circleresults[i].center.x = a / (-2);
//		circleresults[i].center.y = b / (-2);
//		circleresults[i].radius = double(sqrt(a * a + b * b - 4 * c) / 2);
//		//
//		float rms = 0;
//		for (j = 0; j < count; j++) {
//			rms += distancepointcircle_pow(pointsx[j], pointsy[j], circleresults[i]);
//		}
//		//
//		for (j = 0; j < count_missing; j++) {
//			index = missing_permutations[i][j];
//			rms -= distancepointcircle_pow(pointsx[index], pointsy[index], circleresults[i]);
//		}
//		rmss[i] = rms;
//	}
//
//
//	delete[] pointsx;
//	delete[] pointsy;
//	delete[] pointsxx;
//	delete[] pointsyy;
//	delete[] pointsxxx;
//	delete[] pointsyyy;
//	delete[] pointsxy;
//	delete[] pointsxyy;
//	delete[] pointsxxy;
//	return; 
//}


//【加速版本2】

void FittingCircle::fitCircle2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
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
	//
	double* circleresult_centerx = new  double[count_missing_permutations];
	double* circleresult_centery = new  double[count_missing_permutations];
	double* circleresult_radius = new  double[count_missing_permutations];
	//
	i = 0;
	for (; i < count_missing_permutations; i++){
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
		circleresult_radius[i] =sqrt(a * a + b * b - 4 * c) / 2;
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










//void FittingCircle::fitCircle2D_wods_except(const std::vector<Point2f>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
//{
//	int count_missing_permutations = missing_permutations.size();
//
//	circleresults.resize(count_missing_permutations);
//	rmss.resize(count_missing_permutations);
//
//	if (count_missing_permutations == 0) {
//		return;
//	}
//
//	int count = points.size(); 
//	int count_missing = missing_permutations[0].size();
//	int i, j;
//
//
//	//
//	float* circleresult_centerx = new  float[count_missing_permutations];
//	float* circleresult_centery = new  float[count_missing_permutations];
//	float* circleresult_radius = new  float[count_missing_permutations];
//	//
//	i = 0;
//	for (; i < count_missing_permutations; i++) {
//		//
//		vector<cv::Point2f> pointsfit = points;
//		if (count_missing >0) {
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), [](int a, int b) {
//				return a > b; // 比较函数返回a大于b
//			});
//			//
//			for (j = 0; j < count_missing;j++) {
//				pointsfit.erase(pointsfit.begin()+ missing_permutations[i][j]);
//			}
//		}
//
//		Point2f pdCenter;
//		double dRadius;
//		FitCircleWithLeastSquare(pointsfit, pdCenter, dRadius);
//		//
//		circleresult_centerx[i] = pdCenter.x;
//		circleresult_centery[i] = pdCenter.y;
//		circleresult_radius[i] = dRadius;
//	}
//
//
//
//	for (i = 0; i < count_missing_permutations; i++) {
//		circleresults[i].center.x = circleresult_centerx[i];
//		circleresults[i].center.y = circleresult_centery[i];
//		circleresults[i].radius = circleresult_radius[i];
//		//
//		float rms = 0;
//		for (j = 0; j < count; j++) {
//			rms += distancepointcircle_pow(points[j].x, points[j].y, circleresults[i]);
//		}
//		//
//		for (j = 0; j < count_missing; j++) {
//			int index = missing_permutations[i][j];
//			rms -= distancepointcircle_pow(points[index].x, points[index].y, circleresults[i]);
//		}
//		rmss[i] = rms;
//	}
//
//
//
//
//	delete[]  circleresult_centerx;
//	delete[]  circleresult_centery;
//	delete[]  circleresult_radius;
//	return;
//}
//











void FittingCircle::fitCircle2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<InsCircle>& circleresults, vector<float>& rmss)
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
	//
	double* circleresult_centerx = new  double[count_save_permutations];
	double* circleresult_centery = new  double[count_save_permutations];
	double* circleresult_radius = new  double[count_save_permutations];
	//
	i = 0;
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





bool FittingCircle::LeastSquareCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle) {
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




//【3】
bool FittingCircle::FitCircleWithLeastSquare(vector<cv::Point2d> pdPoints, cv::Point2d& pdCenter, double& dRadius)
{
	int count = pdPoints.size();
	if (count < 3) {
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
		X1 += p.x;
		Y1 += p.y;
		X2 += p.x * p.x;
		Y2 += p.y * p.y;
		X3 += p.x * p.x * p.x;
		Y3 += p.y * p.y * p.y;
		X1Y1 += p.x * p.y;
		X1Y2 += p.x * p.y * p.y;
		X2Y1 += p.x * p.x * p.y;
	}


	//
	double C = count * X2 - X1 * X1;
	double D = count * X1Y1 - X1 * Y1;
	double E = count * X3 + count * X1Y2 - (X2 + Y2) * X1;
	double G = count * Y2 - Y1 * Y1;
	double H = count * X2Y1 + count * Y3 - (X2 + Y2) * Y1;
	double a = (H * D - E * G) / (C * G - D * D);
	double b = (H * C - E * D) / (D * D - G * C);
	double c = -(a * X1 + b * Y1 + X2 + Y2) / count;


	//
	double A = a / (-2);
	double B = b / (-2);
	double R = double(sqrt(a * a + b * b - 4 * c) / 2);
	pdCenter.x = A;
	pdCenter.y = B;
	dRadius = R;
	return true;
}
