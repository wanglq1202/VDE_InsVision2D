#include"pch.h"
#include"ColorBinary.h"
#include"LicenseChecker.h"



#ifdef INSCOLOR_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif





extern "C" DLL_API  RUNTYPE CreateColorBinaryToolInstance(ColorBinaryTool*& colortool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	colortool = new ColorBinaryTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyColorBinaryToolInstance(ColorBinaryTool* colortool) {
	if (colortool != nullptr) {
		delete colortool;
	}
	colortool = nullptr;
}


extern "C" DLL_API  int Run_ColorBinaryTool(ColorBinaryTool* colortool, ccInsImage imageinput, cv::Mat* imageresult, ccInsColorThresh* colorthreshs, int colorthreshsnum) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimageresult = *imageresult;
	//
	vector<ccInsColorThresh> colorthreshs_v(colorthreshsnum);
	for (int i = 0; i < colorthreshsnum;i++) {
		colorthreshs_v[i] = colorthreshs[i];
	}
	//
	return colortool->Run(matimageInput, matimageresult, colorthreshs_v);
}
