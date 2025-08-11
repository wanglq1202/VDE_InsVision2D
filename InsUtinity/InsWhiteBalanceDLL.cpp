#pragma once
#include"pch.h"
#include"InsWhiteBalance.h"
#include"LicenseChecker.h"

#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



extern "C" DLL_API RUNTYPE CreateInsWhiteBalanceInstance(InsWhiteBalance *& inswhitebalancetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	inswhitebalancetool = new InsWhiteBalance();
	//
	return res;
}


extern "C" DLL_API void DestroyInsWhiteBalanceInstance(InsWhiteBalance *inswhitebalancetool) {
	if (inswhitebalancetool != nullptr) {
		delete inswhitebalancetool;
	}
	inswhitebalancetool = nullptr;
}




extern "C" DLL_API bool CalibBalanceRatioWhiteBalance(InsWhiteBalance *inswhitebalancetool, ccInsImage R, ccInsImage G, ccInsImage B) {
	cv::Mat matR = transMyImagetoMat(R);
	cv::Mat matG = transMyImagetoMat(G);
	cv::Mat matB = transMyImagetoMat(B);
	//
	return inswhitebalancetool->CalibBalanceRatio(matR, matG, matB);
}



extern "C" DLL_API bool RunMergedImageWhiteBalance(InsWhiteBalance *inswhitebalancetool, ccInsImage R,  ccInsImage G, ccInsImage B,
	cv::Mat* imgColor, cv::Mat* imgMin, cv::Mat* imgMax, cv::Mat* imgMid,int flag) {
	cv::Mat matR = transMyImagetoMat(R);
	cv::Mat matG = transMyImagetoMat(G);
	cv::Mat matB = transMyImagetoMat(B);
	//
	return inswhitebalancetool->RunMergedImage(matR, matG, matB,*imgColor, *imgMin,  *imgMax, *imgMid, flag);
}



//
extern "C" DLL_API void GetBalanceRatioWhiteBalance(InsWhiteBalance *inswhitebalancetool, OUT float&ratioR, OUT float&ratioG, OUT float&ratioB) {
	inswhitebalancetool->getBalanceRatio(ratioR, ratioG, ratioB);
}



extern "C" DLL_API void  SetBalanceRatioWhiteBalance(InsWhiteBalance *inswhitebalancetool,  float ratioR,  float ratioG,  float ratioB) {
	inswhitebalancetool->setBalanceRatio( ratioR,  ratioG, ratioB);
}



extern "C" DLL_API void ResetBalanceRatioWhiteBalance(InsWhiteBalance *inswhitebalancetool) {
	inswhitebalancetool->resetBalanceRatio();

}