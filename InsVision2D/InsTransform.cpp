#pragma once
#include"pch.h"
#include"InsTransform.h"



//【1】
InsTransform2DLinear::InsTransform2DLinear()
{
	_translationX = 0.0;
	_translationY = 0.0;
	_rotation = 0.0;
	_rotationX = 0.0;
	_rotationY = 0.0;
	_scaling = 1.0;
	_scalingX = 1.0;
	_scalingY = 1.0;
	_skew = 0.0;
	_aspect = _scalingY / _scalingX;
	_matrix = CreateMatrix2();
}

InsTransform2DLinear::InsTransform2DLinear(const InsTransform2DLinear& other)
{
	_translationX = other._translationX;
	_translationY = other._translationY;
	_rotation = other._rotation;
	_rotationX = other._rotationX;
	_rotationY = other._rotationY;
	_scaling = other._scaling;
	_scalingX = other._scalingX;
	_scalingY = other._scalingY;
	_skew = other._skew;
	_aspect = other._aspect;
	_matrix = other._matrix;
}




//【2】
//void InsTransform2DLinear::SetTranslationX(double value) {
//	_translationX = value;
//	//_matrix = CreateMatrix2();
//}
//
//void InsTransform2DLinear::SetTranslationY(double value) {
//	_translationY = value;
//	//_matrix = CreateMatrix2();
//}

void InsTransform2DLinear::SetRotation(double value) {
	_rotation = value;
	_rotationX = _rotation;
	_rotationY = _rotation + _skew;
	_matrix = CreateMatrix2();
}

void InsTransform2DLinear::SetScaling(double value) {
	_scaling = value;
	_scalingX = _scaling;
	_scalingY = _scaling * _aspect;
	_matrix = CreateMatrix2();
}

void InsTransform2DLinear::SetSkew(double value) {
	_skew = value;
	_rotationY = _rotation + _skew;
	_matrix = CreateMatrix2();
}

void InsTransform2DLinear::SetAspect(double value) {
	_aspect = value;
	_scalingY = _scaling * _aspect;
	_matrix = CreateMatrix2();
}

void InsTransform2DLinear::GetTransformMatrix(TransformMatrix& transformMatrix) {
	transformMatrix._matrix00 = this->_matrix(0, 0);
	transformMatrix._matrix10 = this->_matrix(1, 0);
	transformMatrix._matrix11 = this->_matrix(1, 1);
	transformMatrix._matrix01 = this->_matrix(0, 1);

	//
	transformMatrix._translationX = this->_translationX;
	transformMatrix._translationY = this->_translationY;
	transformMatrix._rotation = this->_rotation;
	transformMatrix._rotationX = this->_rotationX;
	transformMatrix._rotationY = this->_rotationY;
	transformMatrix._scaling = this->_scaling;
	transformMatrix._scalingX = this->_scalingX;
	transformMatrix._scalingY = this->_scalingY;
	transformMatrix._skew = this->_skew;
	transformMatrix._aspect = this->_aspect;
}

//【3】
//【！】这个应该是link想要调用的函数
void InsTransform2DLinear::GetMatrixElementsTranslation(double& elem00, double& elem01, double& elem10, double& elem11,
	double& translationX, double& translationY)
{
	elem00 = _matrix(0, 0);
	elem01 = _matrix(0, 1);
	elem10 = _matrix(1, 0);
	elem11 = _matrix(1, 1);
	translationX = _translationX;
	translationY = _translationY;
}

double InsTransform2DLinear::GetMatrixElement(int row, int col)
{
	return _matrix(row, col);
}

vector<double> InsTransform2DLinear::GetMatrix()
{
	return vector<double>{_matrix(0, 0), _matrix(0, 1), _matrix(1, 0), _matrix(1, 1)};
}

void InsTransform2DLinear::SetSCalingAspectRotationSkewTranslation(double scaling, double aspect, double rotation, double skew, double translationX, double translationY)
{
	SetScaling(scaling);
	SetAspect(aspect);
	SetRotation(rotation);
	SetSkew(skew);
	this->_translationX = translationX;
	this->_translationY = translationY;
	_matrix = CreateMatrix2();

}

void InsTransform2DLinear::SetScalingsRotationsTranslation(double scalingX, double scalingY, double rotationX, double rotationY, double translationX, double translationY)
{
	SetScaling(scalingX);
	SetAspect(scalingY / scalingX);
	SetRotation(rotationX);
	SetSkew(rotationY - rotationX);
	this->_translationX = translationX;
	this->_translationY = translationY;
	_matrix = CreateMatrix2();
}

void InsTransform2DLinear::SetMatrixElement(int row, int column, double value)
{
	_matrix(row, column) = value;
	_rotation = atan(_matrix(1, 0) / _matrix(0, 0));
	_rotationX = _rotation;
	_rotationY = atan(-_matrix(0, 1) / _matrix(1, 1));
	_skew = _rotationY - _rotationX;
	_scaling = _matrix(0, 0) / cos(_rotationX);
	_scalingX = _scaling;
	_scalingY = _matrix(1, 1) / cos(_rotationY);
	_aspect = _scalingY / _scalingX;
}

void InsTransform2DLinear::matrixToSingleValues()
{
	if (_matrix(0, 0) != 0.0)
	{
		_rotation = insmathobject.normalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0)));
		_rotationX = _rotation;
		_scaling = _matrix(0, 0) / cos(_rotationX);
		if (_scaling < 0)
		{
			_rotation += PI;
			_rotation = insmathobject.normalizeAngle(_rotation);
			_scaling = _matrix(0, 0) / cos(_rotationX);
		}
	}
	else
	{
		_rotation = insmathobject.normalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0)));
		_scaling = _matrix(1, 0) / sin(_rotation);
		if (_scaling < 0)
		{
			_rotation += PI;
			_rotation = insmathobject.normalizeAngle(_rotation);
			_scaling = _matrix(1, 0) / sin(_rotation);
		}
	}
	if (_matrix(1, 1) != 0.0)
	{
		_rotationY = insmathobject.normalizeAngle(atan(-_matrix(0, 1) / _matrix(1, 1)));
		_scalingY = _matrix(1, 1) / cos(_rotationY);
		if (_scalingY < 0)
		{
			_rotationY += PI;
			_rotationY = insmathobject.normalizeAngle(_rotationY);

			_scalingY = _matrix(1, 1) / cos(_rotationY);
		}
	}
	else
	{
		_rotationY = insmathobject.normalizeAngle(atan(-_matrix(0, 1) / _matrix(1, 1)));
		_scalingY = -_matrix(0, 1) / sin(_rotationY);
		if (_scalingY < 0)
		{
			_rotationY += PI;
			_rotationY = insmathobject.normalizeAngle(_rotationY);
			_scalingY = -_matrix(0, 1) / sin(_rotationY);
		}

	}

	_skew = insmathobject.normalizeAngle(_rotationY - _rotationX);
	_rotation = insmathobject.normalizeAngle(_rotation);
	_rotationY = insmathobject.normalizeAngle(_rotationY);
	_aspect = _scalingY / _scalingX;
}

void InsTransform2DLinear::SetMatrixElementsTranslation(double elem00, double elem01, double elem10, double elem11, double translationX, double translationY)
{
	SetMatrixElement(0, 0, elem00);
	SetMatrixElement(0, 1, elem01);
	SetMatrixElement(1, 0, elem10);
	SetMatrixElement(1, 1, elem11);
	this->_translationX = translationX;
	this->_translationY = translationY;
	//
	if (_matrix(0, 0) != 0.0)
	{
		_rotation = insmathobject.normalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0)));
		_scaling = _matrix(0, 0) / cos(_rotationX);
		if (_scaling < 0)
		{
			_rotation += PI;
			_rotation = insmathobject.normalizeAngle(_rotation);
			_rotationX = _rotation;
			_scaling = _matrix(0, 0) / cos(_rotationX);
			_scaling = sqrt((_matrix(0, 0) * _matrix(0, 0)) + (_matrix(1, 0) * _matrix(1, 0)));
			_scalingX = _scaling;

		}
		_rotationX = _rotation;
	}
	else
	{
		_rotation = insmathobject.normalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0)));
		_scaling = _matrix(1, 0) / sin(_rotation);
		if (_scaling < 0)
		{
			_rotation += PI;
			_rotation = insmathobject.normalizeAngle(_rotation);
			_scaling = sqrt((_matrix(0, 0) * _matrix(0, 0)) + (_matrix(1, 0) * _matrix(1, 0)));
			_scalingX = _scaling;
		}
		_rotationX = _rotation;
	}
	if (_matrix(1, 1) != 0.0)
	{
		_rotationY = insmathobject.normalizeAngle(atan(-_matrix(0, 1) / _matrix(1, 1)));
		_scalingY = _matrix(1, 1) / cos(_rotationY);
		if (_scalingY < 0)
		{
			_rotationY += PI;
			_rotationY = insmathobject.normalizeAngle(_rotationY);
			_scalingY = sqrt((_matrix(0, 1) * _matrix(0, 1)) + (_matrix(1, 1) * _matrix(1, 1)));
		}
		_rotationX = _rotation;
	}
	else
	{
		_rotationY = insmathobject.normalizeAngle(atan(-_matrix(0, 1) / _matrix(1, 1)));
		_scalingY = -_matrix(0, 1) / sin(_rotationY);
		if (_scalingY < 0)
		{
			_rotationY += PI;
			_rotationY = insmathobject.normalizeAngle(_rotationY);
			_scalingY = sqrt((_matrix(0, 1) * _matrix(0, 1)) + (_matrix(1, 1) * _matrix(1, 1)));
		}
		_rotationX = _rotation;

	}
	_skew = insmathobject.normalizeAngle(_rotationY - _rotationX);
	_rotation = insmathobject.normalizeAngle(_rotation);
	_rotationX = _rotation;
	_rotationY = insmathobject.normalizeAngle(_rotationY);
	_aspect = _scalingY / _scalingX;


	//if (_matrix(0, 0) != 0.0)
	//{
	//	SetRotation(NormalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0))));
	//	SetScaling(_matrix(0, 0) / cos(_rotationX));
	//	if (_scaling < 0)
	//	{
	//		SetRotation(_rotation + PI);
	//		SetRotation(NormalizeAngle(_rotation));
	//		SetScaling(_matrix(0, 0) / cos(_rotationX));
	//	}
	//}
	//else
	//{
	//	SetRotation(NormalizeAngle(atan(_matrix(1, 0) / _matrix(0, 0))));
	//	SetScaling(_matrix(1, 0) / sin(_rotation));
	//	if (_scaling < 0)
	//	{
	//		SetRotation(_rotation + PI);
	//		SetRotation(NormalizeAngle(_rotation));
	//		SetScaling(_matrix(1, 0) / sin(_rotation));
	//	}
	//}
	//if (_matrix(1, 1) != 0.0)
	//{
	//	_rotationY = NormalizeAngle(atan(-_matrix(1, 0) / _matrix(1, 1)));
	//	_scalingY = _matrix(1, 1) / cos(_rotationY);
	//	if (_scalingY < 0)
	//	{
	//		_rotationY += PI;
	//		_rotationY = NormalizeAngle(_rotationY);
	//		_scalingY = _matrix(1, 1) / cos(_rotationY);
	//	}
	//}
	//else
	//{
	//	_rotationY = NormalizeAngle(atan(-_matrix(0, 1) / _matrix(1, 1)));
	//	_scalingY = -_matrix(0, 1) / sin(_rotationY);
	//	if (_scalingY < 0)
	//	{
	//		_rotationY += PI;
	//		_rotationY = NormalizeAngle(_rotationY);
	//		_scalingY = -_matrix(0, 1) / sin(_rotationY);
	//	}
	//}
	//SetSkew(NormalizeAngle(_rotationY - _rotationX));
	//SetRotation(NormalizeAngle(_rotation));
	//_rotationY = NormalizeAngle(_rotationY);
	//SetAspect(_scalingY / _scalingX);
}

void InsTransform2DLinear::GetCoordinationXY(double rad, double& x, double& y)
{
	x = 0;
	y = 0;
	rad = insmathobject.normalizeAngle(rad);

	if (rad >= 0 && rad < PI / 2)
	{
		x = cos(rad);
		y = sin(rad);
	}
	else if (rad >= PI / 2 && rad <= PI)
	{
		x = -cos(PI - rad);
		y = sin(PI - rad);
	}
	else if (rad <= 0 && rad > -PI / 2)
	{
		x = cos(-rad);
		y = -sin(-rad);
	}
	else if (rad >= -PI && rad <= -PI / 2)
	{
		x = -cos(rad + PI);
		y = -sin(rad + PI);
	}
}




InsTransform2DLinear InsTransform2DLinear::Compose(InsTransform2DLinear rightSide)
{
	Matrix<double, 2, 2> rightSideMatrix = rightSide._matrix;
	InsTransform2DLinear outTransform;
	Matrix<double, 3, 3> rightSideMatrix_t;
	rightSideMatrix_t(0, 0) = rightSideMatrix(0, 0);
	rightSideMatrix_t(0, 1) = rightSideMatrix(0, 1);
	rightSideMatrix_t(0, 2) = rightSide._translationX;
	rightSideMatrix_t(1, 0) = rightSideMatrix(1, 0);
	rightSideMatrix_t(1, 1) = rightSideMatrix(1, 1);
	rightSideMatrix_t(1, 2) = rightSide._translationY;
	rightSideMatrix_t(2, 0) = 0;
	rightSideMatrix_t(2, 1) = 0;
	rightSideMatrix_t(2, 2) = 1;

	Matrix<double, 3, 3> matrix_t;
	matrix_t(0, 0) = _matrix(0, 0);
	matrix_t(0, 1) = _matrix(0, 1);
	matrix_t(0, 2) = _translationX;
	matrix_t(1, 0) = _matrix(1, 0);
	matrix_t(1, 1) = _matrix(1, 1);
	matrix_t(1, 2) = _translationY;
	matrix_t(2, 0) = 0;
	matrix_t(2, 1) = 0;
	matrix_t(2, 2) = 1;

	Matrix<double, 3, 3> resultMatrix = matrix_t * rightSideMatrix_t;
	return CreateInsTransform2DLinearByMatrix(resultMatrix);


}






InsTransform2DLinear InsTransform2DLinear::Invert()
{
	Matrix<double, 3, 3> matrix_t;
	matrix_t(0, 0) = _matrix(0, 0);
	matrix_t(0, 1) = _matrix(0, 1);
	matrix_t(0, 2) = _translationX;

	matrix_t(1, 0) = _matrix(1, 0);
	matrix_t(1, 1) = _matrix(1, 1);
	matrix_t(1, 2) = _translationY;

	matrix_t(2, 0) = 0;
	matrix_t(2, 1) = 0;
	matrix_t(2, 2) = 1;

	Matrix<double, 3, 3> matrix_Inverse = matrix_t.inverse();
	return CreateInsTransform2DLinearByMatrix(matrix_Inverse);
}

void InsTransform2DLinear::SetMatrixElementsTranslation(InsTransform2DLinear& trans, double elem00, double elem01, double elem10, double elem11, double translationX, double translationY)
{
	trans.SetMatrixElement(0, 0, elem00);
	trans.SetMatrixElement(0, 1, elem01);
	trans.SetMatrixElement(1, 0, elem10);
	trans.SetMatrixElement(1, 1, elem11);
	trans._translationY = translationY;
	trans._translationX = translationX;
	if (trans._matrix(0, 0) != 0.0)
	{
		trans._rotation = insmathobject.normalizeAngle(atan(trans._matrix(1, 0) / trans._matrix(0, 0)));
		trans._scaling = trans._matrix(0, 0) / cos(trans._rotationX);
		if (trans._scaling < 0)
		{
			trans._rotation += PI;
			trans._rotation = insmathobject.normalizeAngle(trans._rotation);
			trans._scaling = trans._matrix(0, 0) / cos(trans._rotationX);
		}
	}
	else
	{
		trans._rotation = insmathobject.normalizeAngle(atan(trans._matrix(1, 0) / trans._matrix(0, 0)));
		trans._scaling = trans._matrix(1, 0) / sin(trans._rotation);
		if (trans._scaling < 0)
		{
			trans._rotation += PI;
			trans._rotation = insmathobject.normalizeAngle(trans._rotation);
			trans._scaling = trans._matrix(1, 0) / sin(trans._rotation);
		}
	}
	if (trans._matrix(1, 1) != 0.0)
	{
		trans._rotationY = insmathobject.normalizeAngle(atan(-trans._matrix(0, 1) / trans._matrix(1, 1)));
		trans._scalingY = trans._matrix(1, 1) / cos(trans._rotationY);
		if (trans._scalingY < 0)
		{
			trans._rotationY += PI;
			trans._rotationY = insmathobject.normalizeAngle(trans._rotationY);

			trans._scalingY = trans._matrix(1, 1) / cos(trans._rotationY);
		}
	}
	else
	{
		trans._rotationY = insmathobject.normalizeAngle(atan(-trans._matrix(0, 1) / trans._matrix(1, 1)));
		trans._scalingY = -trans._matrix(0, 1) / sin(trans._rotationY);
		if (trans._scalingY < 0)
		{
			trans._rotationY += PI;
			trans._rotationY = insmathobject.normalizeAngle(trans._rotationY);
			trans._scalingY = -_matrix(0, 1) / sin(trans._rotationY);
		}

	}
	trans.SetSkew(insmathobject.normalizeAngle(trans._rotationY - trans._rotationX));
	trans.SetRotation(insmathobject.normalizeAngle(trans._rotation));
	trans._rotationY = insmathobject.normalizeAngle(trans._rotationY);
	trans.SetAspect(trans._scalingY / trans._scalingX);
}





//【4】
void InsTransform2DLinear::MapPoint(double x, double y, double& mappedX, double& mappedY)
{
	Matrix<double, 2, 1> input = { x,y };
	Matrix<double, 2, 1> transXY = { _translationX,_translationY };
	Matrix<double, 2, 1> mapped = _matrix * input + transXY;
	mappedX = mapped(0, 0);
	mappedY = mapped(1, 0);
}


void InsTransform2DLinear::MapPoints(vector<cv::Point2d> points, vector<cv::Point2d>& mappedPoints)
{
	//[1]
	mappedPoints.clear();
	cv::Point2d pointoutput;

	for (int i = 0; i < points.size(); ++i)
	{
		MapPoint(points[i].x, points[i].y, pointoutput.x, pointoutput.y);
	}
	mappedPoints.push_back(pointoutput);


	//[2]
	//mappedPoints = new List<InsPoint>();
	//double[, ] t = new double[2, points.Count];
	//double[, ] t1 = new double[2, points.Count];
	//for (int i = 0; i < points.Count; ++i)
	//{
	//    t[0, i] = points[i].X;
	//    t[1, i] = points[i].Y;
	//    t1[0, i] = _translationX;
	//    t1[1, i] = _translationY;
	//}
	//Matrix input = new Matrix(t);
	//Matrix transXY = new Matrix(t1);
	//Matrix mapped = _matrix * input + transXY;
	//int count = points.Count;
	//double[] elements = mapped.element;
	//for (int i = 0; i < count; ++i)
	//{
	//    InsPoint p = new InsPoint(elements[i], elements[count + i]);
	//    mappedPoints.Add(p);
	//}
}


void InsTransform2DLinear::MapVector(double x, double y, double& mappedX, double& mappedY)
{
	Matrix<double, 2, 1> input = { x,y };
	Matrix<double, 2, 1> mapped = _matrix * input;
	mappedX = mapped(0, 0);
	mappedY = mapped(1, 0);
}



double  InsTransform2DLinear::MapAngle(double rad) {
	double x0 = 0, y0 = 0, xOut0, yOut0;
	double x1, y1, xOut1, yOut1;
	GetCoordinationXY(rad, x1, y1);
	MapPoint(x0, y0, xOut0, yOut0);
	MapPoint(x1, y1, xOut1, yOut1);
	return atan2(yOut1 - yOut0, xOut1 - xOut0);
}


double InsTransform2DLinear::MapAngle_Degree(double degree)
{
	double rad = DEG2RAD(degree);
	double mappedRad = MapAngle(rad);
	return RAD2DEG(rad);
}


double InsTransform2DLinear::MapArea(double area)
{
	double x0, y0, x1, y1;
	MapVector(1, 0, x0, y0);
	MapVector(0, 1, x1, y1);
	double step = abs(x0 * y1 - x1 * y0);
	return area * step;
}



//【5】
InsTransform2DLinear InsTransform2DLinear::CreateInsTransform2DLinearByMatrix(Matrix<double, 3, 3> matrix3)
{
	InsTransform2DLinear dstTransform;
	dstTransform.SetMatrixElementsTranslation(matrix3(0, 0), matrix3(0, 1), matrix3(1, 0), matrix3(1, 1), matrix3(0, 2), matrix3(1, 2));
	return dstTransform;
}

Matrix<double, 2, 2> InsTransform2DLinear::CreateMatrix2()
{
	Matrix<double, 2, 2> matrix;
	matrix(0, 0) = (_scalingX * cos(_rotationX));
	matrix(0, 1) = (-_scalingX * _aspect * sin(_rotationX + _skew));
	matrix(1, 0) = (_scalingX * sin(_rotationX));
	matrix(1, 1) = (_scalingX * _aspect * cos(_rotationX + _skew));
	return matrix;
}



Matrix<double, 2, 2> InsTransform2DLinear::GetAffineMatrix() {
	return _matrix;
}


bool InsTransform2DLinear::IsDirect(Matrix<double, 2, 2> matrix) {
	return matrix(0, 0)*matrix(1, 1) - matrix(0, 1)*matrix(1, 0) > 0;
}


bool InsTransform2DLinear::IsDirect() {
	return this->_matrix(0, 0)*this->_matrix(1, 1) - this->_matrix(0, 1)*this->_matrix(1, 0) > 0;
}


bool InsTransform2DLinear::IsSimilarity(Matrix<double, 2, 2> matrix) {
	// computation shortcuts
	double a = matrix(0, 0);// trans.m00;
	double b = matrix(0, 1);// trans.m01;
	double c = matrix(1, 0);// trans.m10;
	double d = matrix(1, 1);// trans.m11;

	// determinant
	double k2 = abs(a * d - b * c);

	// test each condition
	if (abs(a * a + b * b - k2) > ACCURACY)
		return false;
	if (abs(c * c + d * d - k2) > ACCURACY)
		return false;
	if (abs(a * a + c * c - k2) > ACCURACY)
		return false;
	if (abs(b * b + d * d - k2) > ACCURACY)
		return false;

	// if each test passed, return true
	return true;
}


bool InsTransform2DLinear::IsSimilarity()// 判断仿射转换是否保持形状，即只存在缩放
{
	// computation shortcuts
	double a = this->_matrix(0, 0);// trans.m00;
	double b = this->_matrix(0, 1);// trans.m01;
	double c = this->_matrix(1, 0);// trans.m10;
	double d = this->_matrix(1, 1);// trans.m11;

	// determinant
	double k2 = abs(a * d - b * c);

	// test each condition
	if (abs(a * a + b * b - k2) > ACCURACY)
		return false;
	if (abs(c * c + d * d - k2) > ACCURACY)
		return false;
	if (abs(a * a + c * c - k2) > ACCURACY)
		return false;
	if (abs(b * b + d * d - k2) > ACCURACY)
		return false;

	// if each test passed, return true
	return true;
}






