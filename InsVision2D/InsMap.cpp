#include"pch.h"
#include"InsMap.h"
#define Accurateness1 1e-5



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




void MapTools::MapAngle(double inputRad, double& outputRad) {
	////[1]
	//double x0 = 0, y0 = 0;
	//double x1, y1;
	//GetCoordinationXY(insmathobject.normalizeAngle(inputRad), x1, y1);
	////
	//double Out0x, Out0y, Out1x, Out1y;
	//MapPoint(x0, y0, Out0x, Out0y);
	//MapPoint(x1, y1, Out1x, Out1y);
	//outputRad = insmathobject.normalizeAngle(atan2(Out1y - Out0y, Out1x - Out0x));



	//[2]
	double x0 = 0, y0 = 0;
	double x1, y1;
	GetCoordinationXY(inputRad, x1, y1);
	//
	double Out0x, Out0y, Out1x, Out1y;
	MapPoint(x0, y0, Out0x, Out0y);
	MapPoint(x1, y1, Out1x, Out1y);
	////【实现1】
	//
	//outputRad = std::atan2(Out1y - Out0y, Out1x - Out0x) - twoPI;
	//while (abs(inputRad- outputRad)>twoPI-1e-8) {
	//	outputRad += twoPI;
	//}

	////【实现2】
	////outputRad = std::atan2(Out1y - Out0y, Out1x - Out0x) - twoPI;
	//double diff = inputRad - outputRad;
	//diff = std::fmod(diff, twoPI);
	//if (diff > twoPI - 1e-8) {
	//	outputRad += twoPI;
	//}
	//else if (diff < -(twoPI - 1e-8)) {
	//	outputRad -= twoPI;
	//}


	//【实现3】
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
}


double MapTools::MapAngle(double inputRad) {
	double outputRad;
	//
	double x0 = 0, y0 = 0;
	double x1, y1;
	GetCoordinationXY(inputRad, x1, y1);
	//
	double Out0x, Out0y, Out1x, Out1y;
	MapPoint(x0, y0, Out0x, Out0y);
	MapPoint(x1, y1, Out1x, Out1y);


	//【实现1】
	//outputRad = std::atan2(Out1y - Out0y, Out1x - Out0x) - twoPI;
	////
	//while (abs(inputRad - outputRad) > twoPI - 1e-8) {
	//	outputRad += twoPI;
	//}
	//return outputRad;


	//【实现2】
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



void MapTools::MapAngles(vector<double> inputRads, vector<double>& outputRads) {
	outputRads.clear();
	double outputRad = 0;
	for (int i = 0; i < inputRads.size(); i++) {
		this->MapAngle(inputRads[i], outputRad);
		outputRads.push_back(outputRad);
	}
	return;
}


void MapTools::MapAngle_Degree(double inputDegree, double& outputDegree) {
	double rad = DEG2RAD(inputDegree);
	double mappedRad = 0;
	MapAngle(rad, mappedRad);
	outputDegree = RAD2DEG(mappedRad);

}


void MapTools::MapAngles_Degree(vector<double> inputDegrees, vector<double>& outputDegrees) {
	outputDegrees.clear();
	double outputDegree = 0;
	for (int i = 0; i < inputDegrees.size(); i++) {
		this->MapAngle_Degree(inputDegrees[i], outputDegree);
		outputDegrees.push_back(outputDegree);
	}
	return;
}

//
void MapTools::MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy) {
	////【实现方法1】
	//Matrix<double, 2, 1> input = { inputPointx,inputPointy };
	//Matrix<double, 2, 1> transXY = { this->translationX,this->translationY };
	//Matrix<double, 2, 1> inputmapped = this->matrixtransform * input + transXY;
	//outputPointx = inputmapped(0, 0);
	//outputPointy = inputmapped(1, 0);

	////【实现方法2】
	outputPointx = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + this->translationX;
	outputPointy = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + this->translationY;
}


void MapTools::MapPoints(vector<double> inputPointsx, vector<double> inputPointsy,
	vector<double>& outputPointsx, vector<double>& outputPointsy) {
	outputPointsx.clear();
	outputPointsy.clear();

	Eigen::MatrixXd input, transXY;
	const int pointsnum = inputPointsx.size();
	input.resize(2, pointsnum);
	transXY.resize(2, pointsnum);
	//
	for (int i = 0; i < pointsnum; ++i)
	{
		input(0, i) = inputPointsx[i];
		input(1, i) = inputPointsy[i];
		transXY(0, i) = this->translationX;
		transXY(1, i) = this->translationY;
	}
	Eigen::MatrixXd mappedpoints = this->matrixtransform * input + transXY;
	for (int i = 0; i < inputPointsx.size(); ++i)
	{
		outputPointsx.push_back(mappedpoints(0, i));
		outputPointsy.push_back(mappedpoints(1, i));
	}

	return;
}



//void MapTools::MapPoints(vector<ccInsPoint> inputPoints,vector<ccInsPoint>& outputPoints) {
//	outputPoints.clear();
//	//
//	Eigen::MatrixXd input, transXY;
//	const int pointsnum = inputPoints.size();
//	input.resize(2, pointsnum);
//	transXY.resize(2, pointsnum);
//	//
//
//	//
//	for (int i = 0; i < pointsnum; ++i)
//	{
//		input(0, i) = inputPoints[i].X;
//		input(1, i) = inputPoints[i].Y;
//
//		transXY(0, i) = this->translationX;
//		transXY(1, i) = this->translationY;
//
//	}
//	Eigen::MatrixXd mappedpoints = this->matrixtransform * input + transXY;
//	ccInsPoint p_temp;
//	//
//	int inputPointssize = inputPoints.size();
//	outputPoints.resize(inputPointssize);
//	for (int i = 0; i < inputPointssize; ++i)
//	{
//		p_temp.X = mappedpoints(0, i);
//		p_temp.Y = mappedpoints(1, i);
//		outputPoints[i] = p_temp;
//	}
//
//	return;
//}




void MapTools::MapPoints(vector<ccInsPoint> inputPoints, vector<ccInsPoint>& outputPoints) {
	outputPoints.clear();
	//
	const int pointsnum = inputPoints.size();
	Matrix<double, 2, 1> transXY = { this->translationX,this->translationY };
	//

	Matrix<double, 2, 1> input;
	Matrix<double, 2, 1> inputmapped;
	//
	outputPoints.resize(pointsnum);
	for (int i = 0; i < pointsnum; ++i)
	{
		input = { inputPoints[i].X,inputPoints[i].Y };
		inputmapped = this->matrixtransform * input + transXY;
		//
		outputPoints[i].X = inputmapped(0, 0);
		outputPoints[i].Y = inputmapped(1, 0);

	}

	return;
}


void MapTools::MapPoints(ccInsPoint* inputPoints, ccInsPoint*& outputPoints, int length) {

	//【实现1】
	Matrix<double, 2, 1> transXY = { this->translationX,this->translationY };
	//
	Matrix<double, 2, 1> input;
	Matrix<double, 2, 1> inputmapped;
	//
	for (int i = 0; i < length; ++i)
	{
		input = { inputPoints[i].X,inputPoints[i].Y };
		//
		inputmapped = this->matrixtransform * input + transXY;
		//
		outputPoints[i].X = inputmapped(0, 0);
		outputPoints[i].Y = inputmapped(1, 0);
	}



	////【实现2】
	//Eigen::MatrixXd input(2, length);
	//Eigen::MatrixXd transXY(2, length);
	////
	//for (int i = 0; i < length; ++i){
	//	input(0, i) = inputPoints[i].X;
	//	input(1, i) = inputPoints[i].Y;

	//	transXY(0, i) = this->translationX;
	//	transXY(1, i) = this->translationY;

	//}
	//Eigen::MatrixXd mappedpoints = this->matrixtransform * input + transXY;
	//ccInsPoint p_temp;
	////
	//for (int i = 0; i < length; ++i){
	//	outputPoints[i].X = mappedpoints(0, i);
	//	outputPoints[i].Y = mappedpoints(1, i);
	//}
	////
	//return;
}



//
void MapTools::MapRectangle(InsRectangle inputrectangle, InsRectangleAffine& outputRectangleAffine) {
	this->MapRectangleAffine(InsRectangleAffine((double)(inputrectangle.x + inputrectangle.width / 2),
		(double)(inputrectangle.y + inputrectangle.height / 2),
		inputrectangle.width, inputrectangle.height, 0, 0),
		outputRectangleAffine);
}


void MapTools::MapRectangles(vector<InsRectangle> inputrectangles, vector<InsRectangleAffine>& outputRectangleAffines) {
	outputRectangleAffines.clear();
	InsRectangleAffine outputRectangleAffine;
	for (int i = 0; i < inputrectangles.size(); i++) {
		this->MapRectangle(inputrectangles[i], outputRectangleAffine);
		outputRectangleAffines.push_back(outputRectangleAffine);
	}
	return;
}




//
void MapTools::MapRectangleAffine(InsRectangleAffine inputrectangleAffine, InsRectangleAffine& outputRectangleAffine) {

	double start = static_cast<double>(cv::getTickCount());


	double cx = inputrectangleAffine.center.x;
	double cy = inputrectangleAffine.center.y;
	double xlen = inputrectangleAffine.width;
	double ylen = inputrectangleAffine.height;
	double rotation = inputrectangleAffine.angle;
	double skew = inputrectangleAffine.angleslant;

	InsTransform2DLinear t1;
	t1.SetSCalingAspectRotationSkewTranslation(1, 1, rotation, skew, 0, 0);

	Matrix<double, 2, 2> m1 = t1.GetAffineMatrix();
	Matrix<double, 2, 2> m2 = Transform2DLinearobj.GetAffineMatrix();

	Matrix<double, 2, 2> mm = m2 * m1;

	double rotx = atan2(mm(1, 0), mm(0, 0));
	double roty = atan2(-mm(0, 1), mm(1, 1));
	skew = roty - rotx;

	Matrix<double, 2, 1> _vx;
	_vx(0, 0) = xlen;
	_vx(1, 0) = 0;

	Matrix<double, 2, 1> _vy;
	_vy(0, 0) = 0;
	_vy(1, 0) = ylen;

	Matrix<double, 2, 1> _x = mm * _vx;
	Matrix<double, 2, 1> _y = mm * _vy;

	xlen = sqrt(_x(0, 0) * _x(0, 0) + _x(1, 0) * _x(1, 0));
	ylen = sqrt(_y(0, 0) * _y(0, 0) + _y(1, 0) * _y(1, 0));

	double ncx, ncy;
	this->MapPoint(cx, cy, ncx, ncy);

	outputRectangleAffine = InsRectangleAffine(ncx, ncy, xlen, ylen, rotx, skew);


	processingtime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return;
}


void MapTools::MapRectangleAffines(vector<InsRectangleAffine> inputrectangleAffines, vector<InsRectangleAffine>& outputRectangleAffines) {
	outputRectangleAffines.clear();
	InsRectangleAffine outputRectangleAffine;
	for (int i = 0; i < inputrectangleAffines.size(); i++) {
		this->MapRectangleAffine(inputrectangleAffines[i], outputRectangleAffine);
		outputRectangleAffines.push_back(outputRectangleAffine);
	}
	return;
}


//
void MapTools::MapPolygon(vector<double> inputpolygonx, vector<double> inputpolygony, vector<double>& outputPolygonx, vector<double>& outputPolygony) {
	//if (transform == null)
	//	return null;
	outputPolygonx.clear();
	outputPolygony.clear();
	MapPoints(inputpolygonx, inputpolygony, outputPolygonx, outputPolygony);


	//if (transform == null)
	//	return null;
	//InsPolygon polygon = new InsPolygon(this);
	//polygon.SelectedSpaceName = toSpaceName;
	//for (int i = 0; i < polygon.Vertices.Count; ++i)
	//{
	//	double x, y;
	//	transform.MapPoint(polygon.GetVertexX(i), polygon.GetVertexY(i), out x, out y);
	//	polygon.SetVertex(i, x, y);
	//}
	//return polygon;
}


void MapTools::MapPolygons(vector<vector<double>> inputpolygonsx, vector<vector<double>> inputpolygonsy,
	vector<vector<double>>& outputPolygonsx, vector<vector<double>>& outputPolygonsy) {
	outputPolygonsx.clear();
	outputPolygonsy.clear();
	vector<double> outputpolygonx, outputpolygony;
	for (int i = 0; i < inputpolygonsx.size(); i++) {
		outputpolygonx.clear();
		outputpolygony.clear();
		this->MapPolygon(inputpolygonsx[i], inputpolygonsy[i], outputpolygonx, outputpolygony);
		outputPolygonsx.push_back(outputpolygonx);
		outputPolygonsy.push_back(outputpolygony);
	}
	return;
}


//
void MapTools::MapCircle(InsCircle inputcircle, InsEllipse& outputEllipse) {
	InsEllipse inputEllipse;
	inputEllipse.Center = inputcircle.center;
	inputEllipse.RadiusL = inputcircle.radius;
	inputEllipse.RadiusS = inputcircle.radius;
	inputEllipse.angle = 0;
	this->MapEllipse(inputEllipse, outputEllipse);

}


void MapTools::MapCircles(vector<InsCircle> inputcircles, vector<InsEllipse>& outputEllipses) {
	outputEllipses.clear();
	InsEllipse outputEllipse;
	for (int i = 0; i < inputcircles.size(); i++) {
		this->MapCircle(inputcircles[i], outputEllipse);
		outputEllipses.push_back(outputEllipse);
	}
	return;
}


//【LinkMapEllipse】



InsEllipse MapTools::TransformCenteredEllipse(InsEllipse ellipseinput, InsTransform2DLinear trans)
{
	double r1 = ellipseinput.RadiusL;
	double r2 = ellipseinput.RadiusS;
	double theta = ellipseinput.angle;

	// precompute some parts
	double r1Sq = r1 * r1;
	double r2Sq = r2 * r2;
	double cot = cos(theta);
	double sit = sin(theta);
	double cotSq = cot * cot;
	double sitSq = sit * sit;

	// compute coefficients of the centered conic
	double A = cotSq / r1Sq + sitSq / r2Sq;
	double B = 2 * cot * sit * (1 / r1Sq - 1 / r2Sq);
	double C = cotSq / r2Sq + sitSq / r1Sq;
	vector<double> coefs{ A, B, C };

	// Compute coefficients of the transformed conic
	vector<double> coefs2 = InsConicsobj.TransformCentered(coefs, trans);

	// reduce conic coefficients to Ellipse
	return ReduceCenteredEllipse(coefs2);
}


InsEllipse MapTools::ReduceCenteredEllipse(vector<double> coefs)
{
	double A = coefs[0];
	double B = coefs[1];
	double C = coefs[2];

	double theta;

	if (abs(A - C) < ACCURACY)
	{
		theta = PI / 4;
	}
	else
	{
		theta = atan2(B, (A - C)) / 2.0;
		if (B < 0)
			theta -= PI;
		theta = InsConicsobj.FormatAngle(theta);
	}

	InsTransform2DLinear Transform2DLinearobj1;
	Transform2DLinearobj1.SetSCalingAspectRotationSkewTranslation(1, 1, -theta, 0, 0, 0);

	vector<double> coefs2 = InsConicsobj.TransformCentered(coefs, Transform2DLinearobj1);

	double f = 1;
	if (coefs2.size() > 5)
		f = abs(coefs[5]);

	double r1, r2;
	if (coefs2[0] < coefs2[2])
	{
		r1 = sqrt(f / coefs2[0]);
		r2 = sqrt(f / coefs2[2]);
	}
	else
	{
		r1 = sqrt(f / coefs2[2]);
		r2 = sqrt(f / coefs2[0]);

		theta = InsConicsobj.FormatAngle(theta + PI / 2);
		theta = min(theta, InsConicsobj.FormatAngle(theta + PI));
	}


	InsEllipse result;
	result.Center.x = 0;
	result.Center.y = 0;
	result.RadiusL = r1;
	result.RadiusS = r2;
	result.angle = theta;
	return result;
}


void MapTools::mapAngle(double cx, double cy, double radius, double theta, double* result)
{
	double x1 = cx + radius * cos(theta);
	double y1 = cy + radius * sin(theta);

	double x0, y0;
	this->MapPoint(cx, cy, x0, y0);

	double x2, y2;
	this->MapPoint(x1, y1, x2, y2);

	*result = atan2(y2 - y0, x2 - x0);
}




//
void MapTools::MapEllipse(InsEllipse inputEllipse, InsEllipse& outputEllipse) {
	////【0416基本稳定版本】
	////【1】
	//outputEllipse = TransformCenteredEllipse(inputEllipse, Transform2DLinearobj);
	//double cx, cy;
	//this->MapPoint(inputEllipse.Center.x, inputEllipse.Center.y, cx, cy);
	//outputEllipse.Center.x = cx;
	//outputEllipse.Center.y = cy;
	////【2】
	//double angle = inputEllipse.angle;
	//while (angle < InsConicsobj.M_PI) angle += InsConicsobj.M_2PI;
	//while (angle > InsConicsobj.M_PI) angle -= InsConicsobj.M_2PI;
	////当前圆direct计算
	//if (abs(InsConicsobj.FormatAngle2(this->MapAngle(inputEllipse.angle)) - outputEllipse.angle) >= 0.01)
	//{
	//	outputEllipse.angle = InsConicsobj.FormatAngle2(outputEllipse.angle + PI);
	//}
	////【3】
	//double Majorx, Majory;
	////
	//double anglemajor = insmathobject.normalizeAngle_2PI(inputEllipse.angle);
	//InsLine Major(inputEllipse.Center, anglemajor);
	//int numpoint;
	//double x0, y0, x1, y1;
	//insmathobject.IntersectLineEllipse(Major, inputEllipse, numpoint, x0, y0, x1, y1);
	//if (anglemajor < halfPI) {
	//	if (x0 > x1) {
	//		Majorx = x0;
	//		Majory = y0;
	//	}
	//	else {
	//		Majorx = x1;
	//		Majory = y1;
	//	}
	//}
	//else if (anglemajor < PI) {
	//	if (y0 > y1) {
	//		Majorx = x0;
	//		Majory = y0;
	//	}
	//	else {
	//		Majorx = x1;
	//		Majory = y1;
	//	}
	//}
	//else if (anglemajor < halfPI * 3) {
	//	if (x0 < x1) {
	//		Majorx = x0;
	//		Majory = y0;
	//	}
	//	else {
	//		Majorx = x1;
	//		Majory = y1;
	//	}
	//}
	//else {
	//	if (y0 < y1) {
	//		Majorx = x0;
	//		Majory = y0;
	//	}
	//	else {
	//		Majorx = x1;
	//		Majory = y1;
	//	}
	//}
	////【4】
	//double Majorx_map, Majory_map;
	//this->MapPoint(Majorx, Majory, Majorx_map, Majory_map);
	//anglemajor = normalizeAngle(insmathobject.AnglePointPoint(outputEllipse.Center.x, outputEllipse.Center.y, Majorx_map, Majory_map));
	//double anglemajor_1;
	//if (anglemajor<0) {
	//	anglemajor_1 = anglemajor + PI;
	//}else{
	//	anglemajor_1 = anglemajor - PI;
	//}
	////【5】
	//double outputEllipseangle0 = normalizeAngle(outputEllipse.angle);
	//double outputEllipseangle1 = normalizeAngle(outputEllipse.angle + PI / 2);
	////
	//if (min(abs(outputEllipseangle1 - anglemajor), abs(outputEllipseangle1 - anglemajor_1)) <
	//	min(abs(outputEllipseangle0 - anglemajor), abs(outputEllipseangle0 - anglemajor_1))) {
	//	if (outputEllipse.angle < 0) {
	//		double temp = outputEllipse.RadiusS;
	//		outputEllipse.RadiusS = outputEllipse.RadiusL;
	//		outputEllipse.RadiusL = temp;
	//		outputEllipse.angle = outputEllipseangle1;
	//	}
	//}
	////
	//if (inputEllipse.angle<0 && outputEllipse.angle>0) {
	//	outputEllipse.angle -= PI;
	//}
	//else if (inputEllipse.angle > 0 && outputEllipse.angle<0) {
	//	outputEllipse.angle += PI;
	//}
	//return;






//【0416测试版本】
	//【1】
	outputEllipse = TransformCenteredEllipse(inputEllipse, Transform2DLinearobj);
	double cx, cy;
	this->MapPoint(inputEllipse.Center.x, inputEllipse.Center.y, cx, cy);
	outputEllipse.Center.x = cx;
	outputEllipse.Center.y = cy;
	//【2】
	double angle = insmathobject.normalizeAngle(inputEllipse.angle);
	//当前圆direct计算
	if (abs(InsConicsobj.FormatAngle2(this->MapAngle(inputEllipse.angle)) - outputEllipse.angle) >= 0.01)
	{
		outputEllipse.angle = InsConicsobj.FormatAngle2(outputEllipse.angle + PI);
	}
	//【3】
	double Majorx, Majory;
	//
	double anglemajor = insmathobject.normalizeAngle(inputEllipse.angle);
	InsLine Major(inputEllipse.Center, anglemajor);
	int numpoint;
	double x0, y0, x1, y1;
	insmathobject.IntersectLineEllipse(Major, inputEllipse, numpoint, x0, y0, x1, y1);
	if (anglemajor > PI / 4 - ACCURACY && anglemajor < PI / 4 * 3) {
		if (y0 > y1) {
			Majorx = x0;
			Majory = y0;
		}
		else {
			Majorx = x1;
			Majory = y1;
		}
	}
	else if (anglemajor > -PI / 4 * 3 - ACCURACY && anglemajor < -PI / 4) {
		if (y0 < y1) {
			Majorx = x0;
			Majory = y0;
		}
		else {
			Majorx = x1;
			Majory = y1;
		}
	}
	else if (anglemajor > -PI / 4 - ACCURACY && anglemajor < PI / 4) {
		if (x0 > x1) {
			Majorx = x0;
			Majory = y0;
		}
		else {
			Majorx = x1;
			Majory = y1;
		}
	}
	else {
		if (x0 < x1) {
			Majorx = x0;
			Majory = y0;
		}
		else {
			Majorx = x1;
			Majory = y1;
		}
	}
	//【4】
	double Majorx_map, Majory_map;
	this->MapPoint(Majorx, Majory, Majorx_map, Majory_map);
	double anglemajormap = insmathobject.normalizeAngle(insmathobject.AnglePointPoint(outputEllipse.Center.x, outputEllipse.Center.y, Majorx_map, Majory_map));
	//【5】
	vector<double> outputEllipseangle0 = { abs(insmathobject.normalizeAngle(outputEllipse.angle) - PI - anglemajormap),
		abs(insmathobject.normalizeAngle(outputEllipse.angle) - anglemajormap),
		abs(insmathobject.normalizeAngle(outputEllipse.angle) + PI - anglemajormap) };
	vector<double> outputEllipseangle1 = { abs(insmathobject.normalizeAngle(outputEllipse.angle + PI / 2) - PI - anglemajormap),
		abs(insmathobject.normalizeAngle(outputEllipse.angle + PI / 2 - anglemajormap)),
		abs(insmathobject.normalizeAngle(outputEllipse.angle + PI / 2) + PI - anglemajormap) };
	//
	if (*min_element(outputEllipseangle0.begin(), outputEllipseangle0.end()) >
		*min_element(outputEllipseangle1.begin(), outputEllipseangle1.end())) {
		double temp = outputEllipse.RadiusS;
		outputEllipse.RadiusS = outputEllipse.RadiusL;
		outputEllipse.RadiusL = temp;
		if (min_element(outputEllipseangle1.begin(), outputEllipseangle1.end()) - outputEllipseangle1.begin() == 0) {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle + PI / 2) - PI;
		}
		else if (min_element(outputEllipseangle1.begin(), outputEllipseangle1.end()) - outputEllipseangle1.begin() == 1) {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle + PI / 2);
		}
		else {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle + PI / 2) + PI;
		}
	}
	else {
		if (min_element(outputEllipseangle0.begin(), outputEllipseangle0.end()) - outputEllipseangle0.begin() == 0) {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle) - PI;
		}
		else if (min_element(outputEllipseangle0.begin(), outputEllipseangle0.end()) - outputEllipseangle0.begin() == 1) {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle);
		}
		else {
			outputEllipse.angle = insmathobject.normalizeAngle(outputEllipse.angle) + PI;
		}
	}
	//
	if (abs(outputEllipse.RadiusL - outputEllipse.RadiusS) < 0.0001) {
		outputEllipse.angle = insmathobject.normalizeAngle(this->Transform2DLinearobj._rotation);
		//outputEllipse.angle = 0;
	}
	return;
}


void MapTools::MapEllipses(vector<InsEllipse> inputEllipses, vector<InsEllipse>& outputEllipses) {
	outputEllipses.clear();
	InsEllipse outputEllipse;
	for (int i = 0; i < inputEllipses.size(); i++) {
		this->MapEllipse(inputEllipses[i], outputEllipse);
		outputEllipses.push_back(outputEllipse);
	}
	return;
}
//














//【圆环、椭圆环】


void  MapTools::MapCircularAnnulusSection(InsCircularAnnulusSection inputcircleAnnulusSection, InsEllipticalAnnulusSection& outputEllipseAnnulusSection) {

	InsEllipticalAnnulusSection inputEllipseAnnulusSection;
	inputEllipseAnnulusSection.x = inputcircleAnnulusSection.x;
	inputEllipseAnnulusSection.y = inputcircleAnnulusSection.y;
	inputEllipseAnnulusSection.radiusl = inputcircleAnnulusSection.radius;
	inputEllipseAnnulusSection.radiuss = inputcircleAnnulusSection.radius;
	inputEllipseAnnulusSection.radiusspan = inputcircleAnnulusSection.radiusspan;
	inputEllipseAnnulusSection.angle = 0;
	inputEllipseAnnulusSection.angleStart = inputcircleAnnulusSection.angleStart;
	inputEllipseAnnulusSection.angleSpan = inputcircleAnnulusSection.angleSpan;
	this->MapEllipticalAnnulusSection(inputEllipseAnnulusSection, outputEllipseAnnulusSection);

}


void  MapTools::MapCircularAnnulusSections(vector<InsCircularAnnulusSection> inputcircleAnnulusSections, vector<InsEllipticalAnnulusSection>& outputEllipseAnnulusSections) {
	outputEllipseAnnulusSections.clear();
	InsEllipticalAnnulusSection outputEllipseAnnulusSection;
	for (int i = 0; i < inputcircleAnnulusSections.size(); i++) {
		this->MapCircularAnnulusSection(inputcircleAnnulusSections[i], outputEllipseAnnulusSection);
		outputEllipseAnnulusSections.push_back(outputEllipseAnnulusSection);
	}
	return;
}




//
void  MapTools::MapEllipticalAnnulusSection(InsEllipticalAnnulusSection inputEllipseAnnulusSection, InsEllipticalAnnulusSection& outputEllipseAnnulusSection) {
	//【1】
	InsEllipse ellipse;
	ellipse.Center.x = inputEllipseAnnulusSection.x;
	ellipse.Center.y = inputEllipseAnnulusSection.y;
	ellipse.RadiusL = inputEllipseAnnulusSection.radiusl;
	ellipse.RadiusS = inputEllipseAnnulusSection.radiuss;
	ellipse.angle = inputEllipseAnnulusSection.angle;
	InsEllipse ellipse_map;
	this->MapEllipse(ellipse, ellipse_map);
	//
	double inputangleSpanover = inputEllipseAnnulusSection.angleSpan - insmathobject.normalizeAngle_2PI(inputEllipseAnnulusSection.angleSpan);
	inputEllipseAnnulusSection.angleSpan = insmathobject.normalizeAngle_2PI(inputEllipseAnnulusSection.angleSpan);
	//【2】
	double  AngleStartInput = insmathobject.normalizeAngle(inputEllipseAnnulusSection.angleStart + inputEllipseAnnulusSection.angle);
	double  AngleEndInput = insmathobject.normalizeAngle(inputEllipseAnnulusSection.angleStart + inputEllipseAnnulusSection.angleSpan + inputEllipseAnnulusSection.angle);
	//
	double AngleMiddleInput = insmathobject.normalizeAngle(inputEllipseAnnulusSection.angleStart + inputEllipseAnnulusSection.angleSpan / 2 + inputEllipseAnnulusSection.angle);
	//
	//计算inputEllipseAnnulusSection外层椭圆与起始直线和终止直线的交点，并对点进行map
	double pstartx_input, pstarty_input, pendx_input, pendy_input;
	double pmiddlex_input, pmiddley_input;
	//
	InsLine linestart(inputEllipseAnnulusSection.x, inputEllipseAnnulusSection.y, AngleStartInput);
	InsLine lineend(inputEllipseAnnulusSection.x, inputEllipseAnnulusSection.y, AngleEndInput);
	InsLine linemiddle(inputEllipseAnnulusSection.x, inputEllipseAnnulusSection.y, AngleMiddleInput);
	int numpoint;
	double x0, y0, x1, y1;
	//[1]
	insmathobject.IntersectLineEllipse(linestart, ellipse, numpoint, x0, y0, x1, y1);
	if (AngleStartInput > PI / 4 - ACCURACY && AngleStartInput < PI / 4 * 3) {
		if (y0 > y1) {
			pstartx_input = x0;
			pstarty_input = y0;
		}
		else {
			pstartx_input = x1;
			pstarty_input = y1;
		}
	}
	else if (AngleStartInput > -PI / 4 * 3 - ACCURACY && AngleStartInput < -PI / 4) {
		if (y0 < y1) {
			pstartx_input = x0;
			pstarty_input = y0;
		}
		else {
			pstartx_input = x1;
			pstarty_input = y1;
		}
	}
	else if (AngleStartInput > -PI / 4 - ACCURACY && AngleStartInput < PI / 4) {
		if (x0 > x1) {
			pstartx_input = x0;
			pstarty_input = y0;
		}
		else {
			pstartx_input = x1;
			pstarty_input = y1;
		}
	}
	else {
		if (x0 < x1) {
			pstartx_input = x0;
			pstarty_input = y0;
		}
		else {
			pstartx_input = x1;
			pstarty_input = y1;
		}
	}
	//[2]
	insmathobject.IntersectLineEllipse(lineend, ellipse, numpoint, x0, y0, x1, y1);
	if (AngleEndInput > PI / 4 - ACCURACY && AngleEndInput < PI / 4 * 3) {
		if (y0 > y1) {
			pendx_input = x0;
			pendy_input = y0;
		}
		else {
			pendx_input = x1;
			pendy_input = y1;
		}
	}
	else if (AngleEndInput > -PI / 4 * 3 - ACCURACY && AngleEndInput < -PI / 4) {
		if (y0 < y1) {
			pendx_input = x0;
			pendy_input = y0;
		}
		else {
			pendx_input = x1;
			pendy_input = y1;
		}
	}
	else if (AngleEndInput > -PI / 4 - ACCURACY && AngleEndInput < PI / 4) {
		if (x0 > x1) {
			pendx_input = x0;
			pendy_input = y0;
		}
		else {
			pendx_input = x1;
			pendy_input = y1;
		}
	}
	else {
		if (x0 < x1) {
			pendx_input = x0;
			pendy_input = y0;
		}
		else {
			pendx_input = x1;
			pendy_input = y1;
		}
	}

	//对交点进行map
	int flagder = 1;
	if (abs(inputEllipseAnnulusSection.angleSpan) > PI) {
		flagder = 0;
	}

	//
	double pstartx_output, pstarty_output, pendx_output, pendy_output;
	this->MapPoint(pstartx_input, pstarty_input, pstartx_output, pstarty_output);
	this->MapPoint(pendx_input, pendy_input, pendx_output, pendy_output);
	//
	double anglestartoutput = insmathobject.AnglePointPoint(ellipse_map.Center.x, ellipse_map.Center.y, pstartx_output, pstarty_output);
	double angleendoutput = insmathobject.AnglePointPoint(ellipse_map.Center.x, ellipse_map.Center.y, pendx_output, pendy_output);
	if (angleendoutput < anglestartoutput) {
		angleendoutput += PI * 2;
	}
	if ((flagder == 1 && angleendoutput - anglestartoutput > PI) ||
		(flagder == 0 && angleendoutput - anglestartoutput < PI)) {
		outputEllipseAnnulusSection.x = ellipse_map.Center.x;
		outputEllipseAnnulusSection.y = ellipse_map.Center.y;
		outputEllipseAnnulusSection.radiusl = ellipse_map.RadiusL;
		outputEllipseAnnulusSection.radiuss = ellipse_map.RadiusS;
		outputEllipseAnnulusSection.angle = ellipse_map.angle;
		outputEllipseAnnulusSection.radiusspan = inputEllipseAnnulusSection.radiusspan;
		outputEllipseAnnulusSection.angleStart = insmathobject.normalizeAngle(anglestartoutput - outputEllipseAnnulusSection.angle);
		outputEllipseAnnulusSection.angleSpan = -(twoPI - (angleendoutput - anglestartoutput)) - inputangleSpanover;
	}
	else {
		outputEllipseAnnulusSection.x = ellipse_map.Center.x;
		outputEllipseAnnulusSection.y = ellipse_map.Center.y;
		outputEllipseAnnulusSection.radiusl = ellipse_map.RadiusL;
		outputEllipseAnnulusSection.radiuss = ellipse_map.RadiusS;
		outputEllipseAnnulusSection.angle = ellipse_map.angle;
		outputEllipseAnnulusSection.radiusspan = inputEllipseAnnulusSection.radiusspan;
		outputEllipseAnnulusSection.angleStart = insmathobject.normalizeAngle(anglestartoutput - outputEllipseAnnulusSection.angle);
		outputEllipseAnnulusSection.angleSpan = angleendoutput - anglestartoutput + inputangleSpanover;
	}



	////测试代码
	//Mat display = cv::Mat::zeros(10000,10000,CV_8UC1);
	//double x = outputEllipseAnnulusSection.x;
	//double y = outputEllipseAnnulusSection.y;
	//double radiusinsidel, radiusoutsidel;
	//double radiusinsides, radiusoutsides;
	//if (outputEllipseAnnulusSection.radiusspan > 1) {
	//	radiusoutsidel = outputEllipseAnnulusSection.radiusl*outputEllipseAnnulusSection.radiusspan;
	//	radiusinsidel = outputEllipseAnnulusSection.radiusl;
	//	//
	//	radiusoutsides = outputEllipseAnnulusSection.radiuss*outputEllipseAnnulusSection.radiusspan;
	//	radiusinsides = outputEllipseAnnulusSection.radiuss;
	//}
	//else {
	//	radiusoutsidel = outputEllipseAnnulusSection.radiusl;
	//	radiusinsidel = outputEllipseAnnulusSection.radiusl*outputEllipseAnnulusSection.radiusspan;
	//	//
	//	radiusoutsides = outputEllipseAnnulusSection.radiuss;
	//	radiusinsides = outputEllipseAnnulusSection.radiuss*outputEllipseAnnulusSection.radiusspan;
	//}
	//double anglestart = RAD2DEG(outputEllipseAnnulusSection.angleStart);
	//double angleSpan = RAD2DEG(outputEllipseAnnulusSection.angleSpan);
	//if (abs(angleSpan) < 1 && abs(angleSpan) > 0.01) {
	//	if (angleSpan > 0) {
	//		angleSpan = 1;
	//	}
	//	else {
	//		angleSpan = -1;
	//	}
	//}
	//double angleend = anglestart + angleSpan;
	//cv::ellipse(display, Point2d(x, y), Size(radiusoutsidel, radiusoutsides),
	//	RAD2DEG(outputEllipseAnnulusSection.angle), anglestart, angleend, 1, FILLED, LINE_8);
	//cv::ellipse(display, Point2d(x, y), Size(radiusinsidel, radiusinsides),
	//	RAD2DEG(outputEllipseAnnulusSection.angle), 0, 360, 0, FILLED, LINE_8);



	return;

}



void  MapTools::MapEllipticalAnnulusSections(vector<InsEllipticalAnnulusSection> inputEllipseAnnulusSections, vector<InsEllipticalAnnulusSection>& outputEllipseAnnulusSections) {
	outputEllipseAnnulusSections.clear();
	InsEllipticalAnnulusSection outputEllipseAnnulusSection;
	for (int i = 0; i < inputEllipseAnnulusSections.size(); i++) {
		this->MapEllipticalAnnulusSection(inputEllipseAnnulusSections[i], outputEllipseAnnulusSection);
		outputEllipseAnnulusSections.push_back(outputEllipseAnnulusSection);
	}
	return;
}
























void MapTools::MapVector(double x, double y, double& mappedX, double& mappedY)
{
	Matrix<double, 2, 1> input = { x,y };
	Matrix<double, 2, 1> mapped = this->matrixtransform * input;
	mappedX = mapped(0, 0);
	mappedY = mapped(1, 0);
}





double MapTools::MapArea(double area)
{
	double x0, y0, x1, y1;
	MapVector(1, 0, x0, y0);
	MapVector(0, 1, x1, y1);
	double step = abs(x0 * y1 - x1 * y0);
	return area * step;
}








void MapTools::SetTransformSCalingAspectRotationSkewTranslation(TransformMatrix transform) {
	Transform2DLinearobj.SetSCalingAspectRotationSkewTranslation(transform._scaling, transform._aspect,
		transform._rotation, transform._skew, transform._translationX, transform._translationY);
	Transform2DLinearobj.GetTransformMatrix(transform);
	this->matrixtransform(0, 0) = transform._matrix00;
	this->matrixtransform(0, 1) = transform._matrix01;
	this->matrixtransform(1, 0) = transform._matrix10;
	this->matrixtransform(1, 1) = transform._matrix11;
	//
	this->matrixtransform00 = transform._matrix00;
	this->matrixtransform01 = transform._matrix01;
	this->matrixtransform10 = transform._matrix10;
	this->matrixtransform11 = transform._matrix11;
	//
	this->translationX = transform._translationX;
	this->translationY = transform._translationY;
	this->rotation = insmathobject.normalizeAngle(transform._rotation);
	this->rotationX = insmathobject.normalizeAngle(transform._rotationX);
	this->rotationY = insmathobject.normalizeAngle(transform._rotationY);
	this->scaling = transform._scaling;
	this->scalingX = transform._scalingX;
	this->scalingY = transform._scalingY;
	this->skew = transform._skew;
	this->aspect = transform._aspect;

}



void MapTools::SetTransformScalingsRotationsTranslation(TransformMatrix transform) {
	Transform2DLinearobj.SetScalingsRotationsTranslation(transform._scalingX, transform._scalingY,
		transform._rotationX, transform._rotationY, transform._translationX, transform._translationY);
	Transform2DLinearobj.GetTransformMatrix(transform);
	this->matrixtransform(0, 0) = transform._matrix00;
	this->matrixtransform(0, 1) = transform._matrix01;
	this->matrixtransform(1, 0) = transform._matrix10;
	this->matrixtransform(1, 1) = transform._matrix11;
	//
	this->matrixtransform00 = transform._matrix00;
	this->matrixtransform01 = transform._matrix01;
	this->matrixtransform10 = transform._matrix10;
	this->matrixtransform11 = transform._matrix11;
	//
	this->translationX = transform._translationX;
	this->translationY = transform._translationY;
	this->rotation = insmathobject.normalizeAngle(transform._rotation);
	this->rotationX = insmathobject.normalizeAngle(transform._rotationX);
	this->rotationY = insmathobject.normalizeAngle(transform._rotationY);
	this->scaling = transform._scaling;
	this->scalingX = transform._scalingX;
	this->scalingY = transform._scalingY;
	this->skew = transform._skew;
	this->aspect = transform._aspect;
}


void MapTools::SetTransformMatrixElementsTranslation(TransformMatrix transform) {
	Transform2DLinearobj.SetMatrixElementsTranslation(transform._matrix00,
		transform._matrix01, transform._matrix10, transform._matrix11, transform._translationX, transform._translationY);
	Transform2DLinearobj.GetTransformMatrix(transform);
	this->matrixtransform(0, 0) = transform._matrix00;
	this->matrixtransform(0, 1) = transform._matrix01;
	this->matrixtransform(1, 0) = transform._matrix10;
	this->matrixtransform(1, 1) = transform._matrix11;
	//
	this->matrixtransform00 = transform._matrix00;
	this->matrixtransform01 = transform._matrix01;
	this->matrixtransform10 = transform._matrix10;
	this->matrixtransform11 = transform._matrix11;
	//
	this->translationX = transform._translationX;
	this->translationY = transform._translationY;
	this->rotation = insmathobject.normalizeAngle(transform._rotation);
	this->rotationX = insmathobject.normalizeAngle(transform._rotationX);
	this->rotationY = insmathobject.normalizeAngle(transform._rotationY);
	this->scaling = transform._scaling;
	this->scalingX = transform._scalingX;
	this->scalingY = transform._scalingY;
	this->skew = transform._skew;
	this->aspect = transform._aspect;
}









void MapTools::SetMatrixElement(TransformMatrix transform, int row, int column, double value) {
	Transform2DLinearobj.SetMatrixElement(row, column, value);
	Transform2DLinearobj.GetTransformMatrix(transform);
	this->matrixtransform(0, 0) = transform._matrix00;
	this->matrixtransform(0, 1) = transform._matrix01;
	this->matrixtransform(1, 0) = transform._matrix10;
	this->matrixtransform(1, 1) = transform._matrix11;
	//
	this->matrixtransform00 = transform._matrix00;
	this->matrixtransform01 = transform._matrix01;
	this->matrixtransform10 = transform._matrix10;
	this->matrixtransform11 = transform._matrix11;
	//
	this->translationX = transform._translationX;
	this->translationY = transform._translationY;
	this->rotation = transform._rotation;
	this->rotationX = transform._rotationX;
	this->rotationY = transform._rotationY;
	this->scaling = transform._scaling;
	this->scalingX = transform._scalingX;
	this->scalingY = transform._scalingY;
	this->skew = transform._skew;
	this->aspect = transform._aspect;
}



vector<double> InsConics::TransformCentered(vector<double> coefs, InsTransform2DLinear trans)
{
	// Extract transform coefficients
	Matrix<double, 2, 2> mat = trans.GetAffineMatrix();
	double a = mat(0, 0);
	double b = mat(1, 0);
	double c = mat(0, 1);
	double d = mat(1, 1);

	// Extract first conic coefficients
	double A = coefs[0];
	double B = coefs[1];
	double C = coefs[2];

	// compute matrix determinant
	double delta = a * d - b * c;
	delta = delta * delta;

	double A2 = (A * d * d + C * b * b - B * b * d) / delta;
	double B2 = (B * (a * d + b * c) - 2 * (A * c * d + C * a * b)) / delta;
	double C2 = (A * c * c + C * a * a - B * a * c) / delta;


	// return only 3 parameters if needed
	if (coefs.size() == 3) {
		return vector<double>{ A2, B2, C2 };
	}


	if (coefs.size() == 9)
	{
		double G = coefs[3];
		double H = coefs[4];
		double I = coefs[5];
		double G2 = (G * d * d + I * b * b - H * b * d) / delta;
		double H2 = (H * (a * d + b * c) - 2 * (G * c * d + I * a * b)) / delta;
		double I2 = (G * c * c + I * a * a - H * a * c) / delta;

		double J = coefs[6];
		double K = coefs[7];
		double L = coefs[8];
		double J2 = (J * d * d + L * b * b - K * b * d) / delta;
		double K2 = (K * (a * d + b * c) - 2 * (J * c * d + L * a * b)) / delta;
		double L2 = (J * c * c + L * a * a - K * a * c) / delta;

		return vector<double>{ A2, B2, C2, G2, H2, I2, J2, K2, L2 };
	}
	// Compute other coefficients
	double D = coefs[3];
	double E = coefs[4];
	double F = coefs[5];
	double D2 = D * d - E * b;
	double E2 = E * a - D * c;
	return vector<double> { A2, B2, C2, D2, E2, F };
}




double InsConics::FormatAngle(double angle)
{
	while (angle > twoPI) angle -= twoPI;
	while (angle < 0) angle += twoPI;
	return angle;

}



double InsConics::FormatAngle2(double angle) {
	while (angle < PI) angle += twoPI;
	while (angle > PI) angle -= twoPI;
	return angle;
}



//3把角度矫正到0~pi之间
double InsConics::FormatAngle3(double angle)
{
	while (angle < 0) {
		angle += PI;
	}

	while (angle > PI) {
		angle -= PI;
	}
	return angle;
}
