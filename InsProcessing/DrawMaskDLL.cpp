#include"pch.h"
#include"DrawMask.h"
#include"LicenseChecker.h"


///////////////////////////////////////////////////////////////////////////////¡¾1¡¿
extern "C" DLL_API  RUNTYPE CreateDrawMaskInstance(DrawMaskTool *& drawmasktool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	drawmasktool = new DrawMaskTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyDrawMaskInstance(DrawMaskTool *drawmasktool) {
	if (drawmasktool != NULL)
		delete drawmasktool;
	drawmasktool = nullptr;
}





extern "C" DLL_API  bool RunDrawMask(DrawMaskTool *drawmasktool, ccInsImage imageInput, cv::Mat* outMat, int FillValue) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat& matimageresult = *outMat;
	bool flag0 = drawmasktool->Run(matimageInput, matimageresult, FillValue);
	//
	return flag0;

}





extern "C" DLL_API  bool RunDrawMask_ref(DrawMaskTool *drawmasktool, ccInsImage& imageInput, int FillValue) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	bool flag0 = drawmasktool->Run(matimageInput ,FillValue);
	//
	return flag0;

}
