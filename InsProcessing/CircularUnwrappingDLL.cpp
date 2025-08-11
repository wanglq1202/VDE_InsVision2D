#include"pch.h"
#include"CircularUnwrapping.h"
#include"LicenseChecker.h"


///////////////////////////////////////////////////////////////////////////////¡¾1¡¿
extern "C" DLL_API  RUNTYPE CreateCircularUnwrappingInstance(circularUnwrappingTool *& CircularUnwrappingtool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	CircularUnwrappingtool = new circularUnwrappingTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyCircularUnwrappingInstance(circularUnwrappingTool *CircularUnwrappingtool) {
	if (CircularUnwrappingtool != NULL)
		delete CircularUnwrappingtool;
}

extern "C" DLL_API  void SetParametersCircularUnwrappingInstance(circularUnwrappingTool *CircularUnwrappingtool, circularUnwrappingParams params) {
	CircularUnwrappingtool->setparameters(params);
}



extern "C" DLL_API  int RunCircularUnwrapping_8grey(circularUnwrappingTool *CircularUnwrappingtool, ccInsImage imageInput, cv::Mat* outMat, ccInsEllipticalAnnulusSection ellipsearc) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat& matimageresult = *outMat;
	bool flag0 = CircularUnwrappingtool->Run_8grey(matimageInput, matimageresult, InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan));
	//
	return flag0;

}



extern "C" DLL_API  int RunCircularUnwrapping_16grey(circularUnwrappingTool *CircularUnwrappingtool, ccInsImage imageInput, cv::Mat* outMat, ccInsEllipticalAnnulusSection ellipsearc) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat& matimageresult = *outMat;
	bool flag0 = CircularUnwrappingtool->Run_16grey(matimageInput, matimageresult, InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan));
	//
	return flag0;

}


extern "C" DLL_API  int RunCircularUnwrapping_16range(circularUnwrappingTool *CircularUnwrappingtool, ccInsImage imageInput, ccInsImage imageInputMask, cv::Mat* outMat, cv::Mat* outMatmask, ccInsEllipticalAnnulusSection ellipsearc) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat matimageInputMask = transMyImagetoMat(imageInputMask);
	cv::Mat& matimageresult = *outMat;
	cv::Mat& matimageresultMask = *outMatmask;

	bool flag0 = CircularUnwrappingtool->Run_16range(matimageInput, matimageInputMask, matimageresult, matimageresultMask, InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan));
	//
	return flag0;

}