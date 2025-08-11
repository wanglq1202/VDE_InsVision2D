#include"pch.h"
#include"InsAffineTransformTool.h"
#include"LicenseChecker.h"



//////////////////////////////////////////////////////////////////////////////////////////////¡¾2¡¿Processing
extern "C" DLL_API RUNTYPE CreateAffineTransformToolInstance(InsAffineTransformTool *& insaffinetransformtool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	insaffinetransformtool = new InsAffineTransformTool();
	//
	return res;
}




extern "C" DLL_API void DestroyAffineTransformToolInstance(InsAffineTransformTool *insaffinetransformtool) {
	if (insaffinetransformtool != nullptr) {
		delete insaffinetransformtool;
	}
	insaffinetransformtool = nullptr;
}





extern "C" DLL_API void SetParameters_AffineTransformTool(InsAffineTransformTool *insaffinetransformtool, ParamNamesAffineTransform parameters) {

	insaffinetransformtool->SetParameters(parameters);
	return;
}




extern "C" DLL_API int Run_InsAffineTransformTool(InsAffineTransformTool *insaffinetransformtool, ccInsImage imageInput, cv::Mat* outMat, cv::Mat* outMat_mask, ccInsAffinedRect roi,int IfROI) {
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	//
	int flag0 = insaffinetransformtool->Run(matimageInput, *outMat, *outMat_mask, roi,  IfROI);
	//
	return flag0;
}

