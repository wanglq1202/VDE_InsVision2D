#include"pch.h"
#include"IPTwoImageTool.h"
#include"LicenseChecker.h"






extern "C" DLL_API RUNTYPE CreateIPTwoImageToolInstance(IPTwoImageTool *& iptwoimagetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iptwoimagetool = new IPTwoImageTool();
	//
	return res;
}




extern "C" DLL_API void DestroyIPTwoImageToolInstance(IPTwoImageTool *iptwoimagetool) {
	if (iptwoimagetool != nullptr) {
		delete iptwoimagetool;
	}
	iptwoimagetool = nullptr;
}



extern "C" DLL_API bool SetIPTwoImageAddParameters(IPTwoImageTool *iptwoimagetool, IPTwoImageAddParameters params) {
	return iptwoimagetool->SetParameters_Add(params);
}




extern "C" DLL_API bool RunIPTwoImageAdd(IPTwoImageTool *iptwoimagetool, ccInsImage image1, ccInsImage image2, cv::Mat* outMat) {
	cv::Mat matimage1 = transMyImagetoMat(image1);
	cv::Mat matimage2 = transMyImagetoMat(image2);
	auto& matimageresult = *outMat;
	//
	bool flag0 = iptwoimagetool->IPTwoImageAddTool(matimage1, matimage2, matimageresult);
	//
	return flag0;
}




extern "C" DLL_API bool SetIPTwoImageSubtractParameters(IPTwoImageTool *iptwoimagetool, IPTwoImageSubtractParameters params) {
	return iptwoimagetool->SetParameters_Subtract(params);
}




extern "C" DLL_API bool RunIPTwoImageSubtract(IPTwoImageTool *iptwoimagetool, ccInsImage image1, ccInsImage image2, cv::Mat* outMat) {
	cv::Mat matimage1 = transMyImagetoMat(image1);
	cv::Mat matimage2 = transMyImagetoMat(image2);
	//
	auto& matimageresult = *outMat;
	bool flag0 = iptwoimagetool->IPTwoImageSubtractTool(matimage1, matimage2, matimageresult);
	//
	return flag0;
}



extern "C" DLL_API bool SetIPTwoImageMinMaxParameters(IPTwoImageTool *iptwoimagetool, IPTwoImageMinMaxParameters params) {
	return iptwoimagetool->SetParameters_MinMax(params);
}




extern "C" DLL_API bool RunIPTwoImageMinMax(IPTwoImageTool *iptwoimagetool, ccInsImage image1, ccInsImage image2, cv::Mat* outMat) {
	cv::Mat matimage1 = transMyImagetoMat(image1);
	cv::Mat matimage2 = transMyImagetoMat(image2);
	auto& matimageresult = *outMat;
	//
	bool flag0 = iptwoimagetool->IPTwoImageMinMaxTool(matimage1, matimage2, matimageresult);
	//
	return flag0;
}





//extern "C" DLL_API bool RunImageStitch1(IPTwoImageTool *iptwoimagetool, ccInsImage* images, int numInput, ccInsImage*&imageResult, int flag) {
//	vector<Mat> matimages;
//	for (int i = 0; i < numInput; i++) {
//		matimages.push_back(transMyImagetoMat(images[i]));
//	}
//	Mat matimageresult;
//	bool flag0 = iptwoimagetool->ImageStitchTool(matimages, matimageresult, flag);
//	imageResult = new ccInsImage();
//	ccInsImage imageTmp = transMattoMyImage(matimageresult);
//	imageResult->height = imageTmp.height;
//	imageResult->width = imageTmp.width;
//	imageResult->stride = imageTmp.stride;
//	imageResult->channels = imageTmp.channels;
//	int length = imageResult->height * imageResult->width * imageResult->channels;
//	imageResult->data = new uchar[length];
//	memcpy(imageResult->data, imageTmp.data, length);
//
//	return flag0;
//}
//
//extern "C" DLL_API bool RunImageStitch2(IPTwoImageTool *iptwoimagetool, ccInsImage* images, int numInput, ccInsImage*&imageResult, ccInsPoint* Origins) {
//	vector<Mat> matimages;
//	vector<cv::Point> points;
//	for (int i = 0; i < numInput; i++) {
//		matimages.push_back(transMyImagetoMat(images[i]));
//		points.push_back(cv::Point(Origins[i].X, Origins[i].Y));
//	}
//	//
//	Mat matimageresult;
//	bool flag0 = iptwoimagetool->ImageStitchTool(matimages, matimageresult, points);
//	imageResult = new ccInsImage();
//	ccInsImage imageTmp = transMattoMyImage(matimageresult);
//	imageResult->height = imageTmp.height;
//	imageResult->width = imageTmp.width;
//	imageResult->stride = imageTmp.stride;
//	imageResult->channels = imageTmp.channels;
//	int length = imageResult->height * imageResult->width * imageResult->channels;
//	imageResult->data = new uchar[length];
//	memcpy(imageResult->data, imageTmp.data, length);
//
//	return flag0;
//}
//
