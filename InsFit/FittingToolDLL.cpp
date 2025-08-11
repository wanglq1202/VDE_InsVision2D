#include"pch.h"
#include"LicenseChecker.h"
#include"FittingToolDLL.h"






//【1】拟合直线
DLL_API RUNTYPE CreateFittingLineInstance(FittingLine  *& fittinglinetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	fittinglinetool = new FittingLine();
	//
	return res;

}


DLL_API void DestroyFittingLineInstance(FittingLine * fittinglinetool) {
	if (fittinglinetool != NULL)
		delete fittinglinetool;
}


DLL_API void SetFittingLinePoints(FittingLine * fittinglinetool, double* PointsInputx, double* PointsInputy, int numPoints) {
	fittinglinetool->PointsInput.resize(numPoints);
	for (int i = 0; i < numPoints;i++) {
		fittinglinetool->PointsInput[i].x = PointsInputx[i];
		fittinglinetool->PointsInput[i].y = PointsInputy[i];
	}
	//
	fittinglinetool->PointsInputNums = numPoints;
}


//
DLL_API bool RunFittingLineTool(FittingLine * fittinglinetool, CFitLineResult_Ins& fitlineresult) {
	InsLine line;
	//
	bool flag = fittinglinetool->run();
	//
	fitlineresult.RMS = fittinglinetool->RMS;
	fitlineresult.lineresult.X = fittinglinetool->lineresult.start.x;
	fitlineresult.lineresult.Y = fittinglinetool->lineresult.start.y;
	fitlineresult.lineresult.Rotation = fittinglinetool->lineresult.angle;
	//
	fitlineresult.used = new int[fittinglinetool->PointsInputNums];
	fitlineresult.Distances = new double[fittinglinetool->PointsInputNums];
	for (int i = 0; i < fittinglinetool->PointsInputNums; i++) {
		fitlineresult.used[i] = fittinglinetool->IfOnLineresult[i];
		fitlineresult.Distances[i] = fittinglinetool->Distances[i];
	}
	//
	return flag;
}


DLL_API bool SetFittingLineParameters(FittingLine * fittinglinetool,double* points_x,double* points_y,int numPoints, ParamNamesFittingLine paramname) {

	vector<cv::Point2d> points;
	for (int i = 0; i < numPoints;i++) {
		points.push_back(cv::Point2d(points_x[i], points_y[i]));
	}
	return fittinglinetool->SetParameters(points,paramname);
}




DLL_API void DestroyFittingLineResultInstance(CFitLineResult_Ins result) {
	if (result.Distances != nullptr) {
		delete[] result.Distances;
		result.Distances = nullptr;
	}
	if (result.used != nullptr) {
		delete[] result.used;
		result.used = nullptr;
	}
}





//【2】拟合圆
//
DLL_API RUNTYPE CreateFittingCircleInstance(FittingCircle  *& fittingcircletool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	fittingcircletool = new FittingCircle();
	//
	return res;
}


DLL_API void DestroyFittingCircleInstance(FittingCircle * fittingcircletool) {
	if (fittingcircletool != NULL)
		delete fittingcircletool;
}


DLL_API void SetFittingCirclePoints(FittingCircle * fittingcircletool, double* PointsInputx, double* PointsInputy, int numPoints) {
	fittingcircletool->PointsInput.clear();
	for (int i = 0; i < numPoints; i++) {
		fittingcircletool->PointsInput.push_back(cv::Point2f(PointsInputx[i], PointsInputy[i]));
	}
}


//
DLL_API bool RunFittingCircleTool(FittingCircle * fittingcircletool, CFitCircleResult_Ins& circleresult) {
	bool flag = fittingcircletool->run();
	//
	int numPoints = fittingcircletool->PointsInput.size();
	//
	circleresult.RMS = fittingcircletool->RMS;
	circleresult.circleresult.CenterX = fittingcircletool->circleresult.center.x;
	circleresult.circleresult.CenterY = fittingcircletool->circleresult.center.y;
	circleresult.circleresult.Radius = fittingcircletool->circleresult.radius;
	//
	circleresult.used = new int[fittingcircletool->PointsInput.size()];
	circleresult.Distances = new double[fittingcircletool->PointsInput.size()];
	for (int i = 0; i < numPoints; i++) {
		circleresult.used[i] = fittingcircletool->IfOnCircleresult[i];
		circleresult.Distances[i] = fittingcircletool->Distances[i];
	}
	//
	return flag;
}



DLL_API bool SetFittingCircleParameters(FittingCircle * fittingcircletool, double* points_x, double* points_y, int numPoints, ParamNamesFittingCircle paramname) {
	vector<cv::Point2d> points;
	for (int i = 0; i < numPoints; i++) {
		points.push_back(cv::Point2d(points_x[i], points_y[i]));
	}
	return fittingcircletool->SetParameters(points, paramname);
}



DLL_API void DestroyFittingCircleResultInstance(CFitCircleResult_Ins result) {
	if (result.Distances != nullptr) {
		delete[] result.Distances;
		result.Distances = nullptr;
	}
	if (result.used != nullptr) {
		delete[] result.used;
		result.used = nullptr;
	}
}




//拟合椭圆
DLL_API RUNTYPE CreateFittingEllipseInstance(FittingEllipse  *& fittingellipsetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	fittingellipsetool = new FittingEllipse();
	//
	return res;
}

DLL_API void DestroyFittingEllipseInstance(FittingEllipse * fittingellipsetool) {
	if (fittingellipsetool != NULL)
		delete fittingellipsetool;
}


DLL_API bool RunFittingEllipseTool(FittingEllipse * fittingellipsetool, CFitEllipseResult_Ins& ellipseresult) {
	bool flag = fittingellipsetool->run();
	//
	int numPoints = fittingellipsetool->PointsInput.size();
	//
	ellipseresult.RMS = fittingellipsetool->RMS;
	ellipseresult.ellipseresult.CenterX = fittingellipsetool->ellipseresult.Center.x;
	ellipseresult.ellipseresult.CenterY = fittingellipsetool->ellipseresult.Center.y;
	ellipseresult.ellipseresult.RadiusX = fittingellipsetool->ellipseresult.RadiusL;
	ellipseresult.ellipseresult.RadiusY = fittingellipsetool->ellipseresult.RadiusS;
	ellipseresult.ellipseresult.Rotation = fittingellipsetool->ellipseresult.angle;
    //
	ellipseresult.used = new int[fittingellipsetool->PointsInput.size()];
	ellipseresult.Distances = new double[fittingellipsetool->PointsInput.size()];
	for (int i = 0; i <numPoints; i++) {
		ellipseresult.used[i] = fittingellipsetool->IfOnEllipseresult[i];
		ellipseresult.Distances[i] = fittingellipsetool->Distances[i];
	}
	//
	return flag;
}


DLL_API bool SetFittingEllipseParameters(FittingEllipse * fittingellipsetool, double* points_x, double* points_y, int numPoints, ParamNamesFittingEllipse paramname) {
	vector<cv::Point2f> points;
	for (int i = 0; i < numPoints; i++) {
		points.emplace_back(points_x[i], points_y[i]);
	}
	//paramname.Threshold_FittingEllipse = 15;
	return fittingellipsetool->SetParameters(points, paramname);
}




DLL_API void DestroyFittingEllipseResultInstance(CFitEllipseResult_Ins result){

	if (result.Distances != nullptr) {
		delete[] result.Distances;
		result.Distances = nullptr;
	}
	if (result.used != nullptr) {
		delete[] result.used;
		result.used = nullptr;
	}
}