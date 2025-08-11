#include"pch.h"
#include"ImageStitch.h"
#include"LicenseChecker.h"

//
//#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
//#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
//#else
//#define DLL_API  __declspec(dllimport)  // 同上
//#endif
//
//
//extern "C" DLL_API  int CreateImageStitchToolInstance(ImageStitchTool*& imagestitchtool) {
//	if (!LicenseChecker::Have2DLicense()) {
//		return false;
//	}
//	imagestitchtool = new ImageStitchTool();
//	return true;
//}
//
//
//extern "C" DLL_API  void DestroyImageStitchToolInstance(ImageStitchTool* imagestitchtool) {
//	if (imagestitchtool != nullptr) {
//		delete imagestitchtool;
//	}
//	imagestitchtool = nullptr;
//}
//
//
//extern "C" DLL_API  void SetParametersImageStitchToolInstance(ImageStitchTool* imagestitchtool, ImageStitchParams params) {
//	imagestitchtool->setparameters(params);
//}
//
//
//
//
//extern "C" DLL_API  int AddimageImageStitchTool(ImageStitchTool* imagestitchtool, ccInsImage imageinput) {
//	cv::Mat matimageInput = transMyImagetoMat(imageinput);
//	return imagestitchtool->Addimage(matimageInput);
//}
//
//
//
//
//
//extern "C" DLL_API  int ReplaceimageImageStitchTool(ImageStitchTool* imagestitchtool, ccInsImage imageinput,int index) {
//	cv::Mat matimageInput = transMyImagetoMat(imageinput);
//	return imagestitchtool->Replaceimage(matimageInput, index);
//}
//
//
//
//
//extern "C" DLL_API  int ClearimageImageStitchTool(ImageStitchTool* imagestitchtool) {
//	return imagestitchtool->Clearimages();
//}
//
//
//
//
//extern "C" DLL_API  int RunImageStitch0(ImageStitchTool* imagestitchtool, cv::Mat* imageresult){
//	cv::Mat& matimageresult = *imageresult;
//	//
//	return imagestitchtool->RunImageStitch0(matimageresult);
//}
//
//
//
//
//extern "C" DLL_API  int RunImageStitch1_Calib(ImageStitchTool* imagestitchtool) {
//	//
//	return imagestitchtool->RunImageStitch1_Calib();
//}
//
//
//
//
//
//extern "C" DLL_API  int RunImageStitch1_Stitch(ImageStitchTool* imagestitchtool, cv::Mat* imageresult) {
//	cv::Mat& matimageresult = *imageresult;
//	//
//	return imagestitchtool->RunImageStitch1_Stitch(matimageresult);
//}

