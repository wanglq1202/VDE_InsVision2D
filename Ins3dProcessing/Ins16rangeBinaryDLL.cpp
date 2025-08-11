#include"pch.h"
#include"LicenseChecker.h"
#include"Ins16rangeBinary.h"




extern "C" DLL_API  RUNTYPE CreateIns16rangeBinaryToolInstance(Ins16rangeBinaryTool*& tool) {
	RUNTYPE res = LicenseChecker::Have3DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	tool = new Ins16rangeBinaryTool();
	//
	return res;
	
}


extern "C" DLL_API  void DestroyIns16rangeBinaryToolInstance(Ins16rangeBinaryTool* tool) {
	if (tool != nullptr) {
		delete tool;
	}
	tool = nullptr;
}


extern "C" DLL_API  int Run_Ins16rangeBinaryTool(Ins16rangeBinaryTool* tool, ccInsImage imageinput, ccInsImage imagemask, int lowThresh, int highThresh, int& pixelnums, double& pixelpercent) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageInputmask = transMyImagetoMat(imagemask);
	//
	return tool->run(matimageInput, matimageInputmask,  lowThresh,  highThresh,  pixelnums, pixelpercent);
}





extern "C" DLL_API  int Run_Ins16rangeBinaryTool_image(Ins16rangeBinaryTool* tool, ccInsImage imageinput, ccInsImage imagemask, int lowThresh, int highThresh, int& pixelnums, double& pixelpercent, cv::Mat* imageresult) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageInputmask = transMyImagetoMat(imagemask);
	//
	cv::Mat& matimageresult = *imageresult;
	//
	return tool->run(matimageInput, matimageInputmask, lowThresh, highThresh, pixelnums, pixelpercent, matimageresult);
}