#pragma once
#include"pch.h"
#include"InsUtinity.h"


#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



extern "C" DLL_API void CreateInsUtinityInstance(InsUtinity *& insutinitytool) {
	insutinitytool = new InsUtinity();
}


extern "C" DLL_API void DestroyInsUtinityInstance(InsUtinity *insutinitytool) {
	if (insutinitytool != nullptr) {
		delete insutinitytool;
	}
	insutinitytool = nullptr;
}




///////////////////////////////【1】cutregion
extern "C" DLL_API bool Run_GrayImage_Cut(InsUtinity *insutinitytool, ccInsImage imageinput,ccInsRectangle rect, cv::Mat* outMat,  int grayoutside) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	//
	cv::Mat& matimageresult = *outMat;
	bool flag0 = insutinitytool->RunCutRegion(matimageInput, matimageresult,cv::Rect(rect.X, rect.Y, rect.Width, rect.Height),  grayoutside);
	//
	return flag0;
}


extern "C" DLL_API bool Run_ColorImage_Cut(InsUtinity *insutinitytool, ccInsImage imageinput, ccInsRectangle rect, cv::Mat* outMat, double* colorOutside) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Scalar colorOutsideScalar = { colorOutside[0],colorOutside[1],colorOutside[2] };
	//
	cv::Mat& matimageresult = *outMat;
	bool flag0 = insutinitytool->RunCutRegion(matimageInput, matimageresult, cv::Rect(rect.X, rect.Y, rect.Width, rect.Height),  colorOutsideScalar);
	//
	return flag0;
}


extern "C" DLL_API bool Run_16RangeImage_Cut(InsUtinity *insutinitytool, ccInsImage imageinput, ccInsImage imagemask, ccInsRectangle rect, cv::Mat* outMatinput, cv::Mat* outMatmask) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imagemask);

	//
	cv::Mat& matimageinputresult = *outMatinput;
	cv::Mat& matimagemaskresult = *outMatmask;

	bool flag0 = insutinitytool->RunCutRegion(matimageInput, matimageMask, matimageinputresult, matimagemaskresult, cv::Rect(rect.X, rect.Y, rect.Width, rect.Height));
	//
	return flag0;
}





////////////////////////////【2】分时频闪
extern "C" DLL_API  bool RunImageSeparate(InsUtinity *insutinitytool, ccInsImage imageInput, int separatenums, cv::Mat** outMat) {
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	vector<cv::Mat*> matimageresults;
	for (int i = 0; i < separatenums; i++) {
		matimageresults.push_back(outMat[i]);
	}
	//
	int flag = insutinitytool->ImageSeparate(matimageInput, separatenums, matimageresults);
	//
	return flag;
}


////////////////////////////【3】

extern "C" DLL_API bool RunImageSplice_8(InsUtinity *insutinitytool, ccInsImage imageInput1, ccInsImage imageInput2, double x, double y, int grayval, cv::Mat* outMat) {
	cv::Mat matimageInput1 = transMyImagetoMat(imageInput1);
	cv::Mat matimageInput2 = transMyImagetoMat(imageInput2);
	//
	auto& matimageresult = *outMat;
	//
	int flag = insutinitytool->ImageSplice_8(matimageInput1, matimageInput2, x, y, grayval, matimageresult);
	//
	return flag;
}




extern "C" DLL_API bool RunImageSplice_16(InsUtinity *insutinitytool, ccInsImage imageInput1, ccInsImage imageInput2, double x, double y, int grayval, cv::Mat* outMat) {
	cv::Mat matimageInput1 = transMyImagetoMat(imageInput1);
	cv::Mat matimageInput2 = transMyImagetoMat(imageInput2);
	//
	auto& matimageresult = *outMat;
	//
	int flag = insutinitytool->ImageSplice_16(matimageInput1, matimageInput2, x, y, grayval, matimageresult);
	//
	return flag;
}




extern "C" DLL_API bool RunImageSplice_24(InsUtinity *insutinitytool, ccInsImage imageInput1, ccInsImage imageInput2, double x, double y, int grayvalr, int grayvalg, int grayvalb, cv::Mat* outMat) {
	cv::Mat matimageInput1 = transMyImagetoMat(imageInput1);
	cv::Mat matimageInput2 = transMyImagetoMat(imageInput2);
	//
	auto& matimageresult = *outMat;
	//
	int flag = insutinitytool->ImageSplice_24(matimageInput1, matimageInput2, x, y, grayvalr, grayvalg, grayvalb, matimageresult);
	//
	return flag;
}



