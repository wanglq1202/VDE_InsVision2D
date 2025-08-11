#include"pch.h"
#include"ImageConvertTool.h"
#include"LicenseChecker.h"



//////////////////////////////////////////////////////////////////////////////////////////////¡¾2¡¿Processing
extern "C" DLL_API RUNTYPE CreateImageConvertToolInstance(ImageConvertTool *& imageconverttool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	imageconverttool = new ImageConvertTool();
	//
	return res;
}




extern "C" DLL_API void DestroyImageConvertToolInstance(ImageConvertTool *imageconverttool) {
	if (imageconverttool != nullptr) {
		delete imageconverttool;
	}
	imageconverttool = nullptr;
}





extern "C" DLL_API void SetParameters_ImageConvertTool(ImageConvertTool *imageconverttool, ParamNamesImageConvert parameters) {

	imageconverttool->SetParameters(parameters);
	return ;
}




extern "C" DLL_API bool Run_ImageConvertTool(ImageConvertTool *imageconverttool, ccInsImage* imageInput,int imageinputnums, cv::Mat** outMat,int imageoutputnum) {
	vector<cv::Mat> ImageInputs;
	for (int i = 0; i < imageinputnums;i++) {
		ImageInputs.push_back(transMyImagetoMat(imageInput[i]));
	}
	//
	vector<cv::Mat> matimageresults;
	bool flag0 = imageconverttool->Run(ImageInputs, matimageresults);
	//
	for (int i = 0; i < imageoutputnum; i++) {
		//*outMat[i] = matimageresults[i].clone();
		*outMat[i] = matimageresults[i];

	}
	//
	return flag0;
}

