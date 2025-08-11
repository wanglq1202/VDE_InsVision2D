#include"pch.h"
#include"IPOneImageTool.h"
#include"LicenseChecker.h"



#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif





//////////////////////////////////////////////////////////////////////////////////////////////【1】IPOneImage
extern "C" DLL_API RUNTYPE CreateIPOneImageInstance(IPOneImageTool *& iponeimagetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimagetool = new IPOneImageTool();

	//
	return res;
}



extern "C" DLL_API void DestroyIPOneImageInstance(IPOneImageTool *iponeimagetool) {
	if (iponeimagetool != nullptr) {
		delete iponeimagetool;
	}
	iponeimagetool = nullptr;
}





//////////////////////////////////////////////////////////////////////////////////////////////【2】旧版本接口函数
extern "C" DLL_API bool SetImageIPOneImage(IPOneImageTool *iponeimagetool, cv::Mat *mat_in) {
	int channels = mat_in->channels();

	if (channels == 1 || channels == 3) {
		iponeimagetool->ImageInput = mat_in->clone();



		//if (mat_in->channels() == 1) {
		//	if (mat_in->step / mat_in->cols >= 2) {
		//		iponeimagetool->ImageInput = cv::Mat(mat_in->rows, mat_in->cols, CV_16UC1, mat_in->data, mat_in->step);
		//	}
		//	else {
		//		iponeimagetool->ImageInput = cv::Mat(mat_in->rows, mat_in->cols, CV_8UC1, mat_in->data, mat_in->step);
		//	}
		//}
		//else if (mat_in->channels() == 3) {
		//	iponeimagetool->ImageInput = cv::Mat(mat_in->rows, mat_in->cols, CV_8UC3, mat_in->data, mat_in->step);
		//}
		//else {
		//	iponeimagetool->ImageInput = cv::Mat(mat_in->rows, mat_in->cols, CV_8UC1);
		//}

		return true;
	}

	return false;
}



extern "C" DLL_API bool SetProcessing(IPOneImageTool *iponeimagetool, int* Flags, int FlagsLength, double* Params, int* ParamsLength, int ParamsLengthLength) {
	vector<int> Flags_v;
	for (int i = 0; i < FlagsLength; i++) {
		Flags_v.push_back(Flags[i]);
	}
	//
	vector<vector<double>> Params_v;
	int index = 0;
	for (int i = 0; i < ParamsLengthLength; i++) {
		int length = ParamsLength[i];
		vector<double> Params_v_temp;
		for (int j = 0; j < length; j++) {
			Params_v_temp.push_back(Params[index]);
			index++;
		}
		Params_v.push_back(Params_v_temp);
	}
	//
	return iponeimagetool->SetProcessing(Flags_v, Params_v);

}



extern "C" DLL_API bool Run_IPOneImage(IPOneImageTool *iponeimagetool, cv::Mat* mat_out) {
	auto& mat = *mat_out;
	bool flag = iponeimagetool->Run();
	if (flag) {
		iponeimagetool->ImageResult.copyTo(mat);
	}
	return flag;
}




//////////////////////////////////////////////////////////////////////////////////////////////【3】康耐视统一接口
	//【1】加减常数
extern "C" DLL_API RUNTYPE CreateIPOneImage_AddSubtractConstantInstance(IPOneImageAddSubtractConstant *& iponeimage_AddSubtractConstanttool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_AddSubtractConstanttool = new IPOneImageAddSubtractConstant();

	//
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_AddSubtractConstantInstance(IPOneImageAddSubtractConstant *iponeimage_AddSubtractConstanttool) {
	if (iponeimage_AddSubtractConstanttool != nullptr) {
		delete iponeimage_AddSubtractConstanttool;
	}
	iponeimage_AddSubtractConstanttool = nullptr;
}


extern "C" DLL_API void SetParameters_AddSubtractConstant(IPOneImageAddSubtractConstant *iponeimage_AddSubtractConstanttool, ParametersAddSubtractConstant params) {
	iponeimage_AddSubtractConstanttool->SetParametersAddSubtractConstant(params);
}


extern "C" DLL_API int Run_IPOneImageAddSubtractConstant(IPOneImageAddSubtractConstant *iponeimage_AddSubtractConstanttool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_AddSubtractConstanttool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_AddSubtractConstanttool->maskrect.Trans()).clone();
	}
	bool flag0 = iponeimage_AddSubtractConstanttool->RunIPOneImageAddSubtractConstant(matimageInput, matimageresult);
	return flag0;
}




//【2】卷积3*3
extern "C" DLL_API RUNTYPE CreateIPOneImage_Convolve3x3Instance(IPOneImageConvolve3x3 *& iponeimage_Convolve3x3tool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Convolve3x3tool = new IPOneImageConvolve3x3();

	//
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_Convolve3x3Instance(IPOneImageConvolve3x3 *iponeimage_Convolve3x3tool) {
	if (iponeimage_Convolve3x3tool != nullptr) {
		delete iponeimage_Convolve3x3tool;
	}
	iponeimage_Convolve3x3tool = nullptr;
}


extern "C" DLL_API void SetParameters_Convolve3x3(IPOneImageConvolve3x3 *iponeimage_Convolve3x3tool, ParametersConvolve3x3 params) {
	iponeimage_Convolve3x3tool->SetParametersConvolve3x3(params);
}


extern "C" DLL_API int Run_IPOneImageConvolve3x3(IPOneImageConvolve3x3 *iponeimage_Convolve3x3tool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Convolve3x3tool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Convolve3x3tool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Convolve3x3tool->RunIPOneImageConvolve3x3(matimageInput, matimageresult);
	return flag0;
}




//【3】卷积n*m
extern "C" DLL_API RUNTYPE CreateIPOneImage_ConvolveNxMInstance(IPOneImageConvolveNxM *& iponeimage_ConvolveNxMtool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_ConvolveNxMtool = new IPOneImageConvolveNxM();
	//
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_ConvolveNxMInstance(IPOneImageConvolveNxM *iponeimage_ConvolveNxMtool) {
	if (iponeimage_ConvolveNxMtool != nullptr) {
		delete iponeimage_ConvolveNxMtool;
	}
	iponeimage_ConvolveNxMtool = nullptr;
}


extern "C" DLL_API void SetParameters_ConvolveNxM(IPOneImageConvolveNxM *iponeimage_ConvolveNxMtool, ParametersConvolveNxM params) {
	iponeimage_ConvolveNxMtool->SetParametersConvolveNxM(params);
}


extern "C" DLL_API int Run_IPOneImageConvolveNxM(IPOneImageConvolveNxM *iponeimage_ConvolveNxMtool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_ConvolveNxMtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_ConvolveNxMtool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_ConvolveNxMtool->RunIPOneImageConvolveNxM(matimageInput, matimageresult);
	return flag0;
}




//【4】灰度均衡化
extern "C" DLL_API RUNTYPE CreateIPOneImage_EqualizeInstance(IPOneImageEqualize *& iponeimage_Equalizetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Equalizetool = new IPOneImageEqualize();
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_EqualizeInstance(IPOneImageEqualize *iponeimage_Equalizetool) {
	if (iponeimage_Equalizetool != nullptr) {
		delete iponeimage_Equalizetool;
	}
	iponeimage_Equalizetool = nullptr;
}



extern "C" DLL_API bool Run_IPOneImageEqualize(IPOneImageEqualize *iponeimage_Equalizetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Equalizetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Equalizetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Equalizetool->RunIPOneImageEqualize(matimageInput, matimageresult);
	return flag0;
}




//【5】Expand
extern "C" DLL_API RUNTYPE CreateIPOneImage_ExpandInstance(IPOneImageExpand *& iponeimage_Expandtool) {


	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Expandtool = new IPOneImageExpand();
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_ExpandInstance(IPOneImageExpand *iponeimage_Expandtool) {
	if (iponeimage_Expandtool != nullptr) {
		delete iponeimage_Expandtool;
	}
	iponeimage_Expandtool = nullptr;
}


extern "C" DLL_API void SetParameters_Expand(IPOneImageExpand *iponeimage_Expandtool, ParametersExpand params) {
	iponeimage_Expandtool->SetParametersExpand(params);
}


extern "C" DLL_API int Run_IPOneImageExpand(IPOneImageExpand *iponeimageExpandtool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimageExpandtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimageExpandtool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimageExpandtool->RunIPOneImageExpand(matimageInput, matimageresult);
	return flag0;
}




extern "C" DLL_API int Run_IPOneImageExpand_16range(IPOneImageExpand *iponeimageExpandtool, ccInsImage imageinput, ccInsImage imagemask,
	cv::Mat* outMat, cv::Mat* outMatmask) {
	cv::Mat& matimageresult = *outMat;
	cv::Mat& matimageresultmask = *outMatmask;
	//
	cv::Mat matimageInput;
	cv::Mat matimageInputMask;
	if (iponeimageExpandtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
		matimageInputMask = transMyImagetoMat(imagemask);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimageExpandtool->maskrect.Trans()).clone();
		matimageInputMask = transMyImagetoMat(imagemask)(iponeimageExpandtool->maskrect.Trans()).clone();

	}
	//
	bool flag0 = iponeimageExpandtool->RunIPOneImageExpand_16range(matimageInput, matimageInputMask, matimageresult, matimageresultmask);
	return flag0;
}



//【6】FlipRotate
extern "C" DLL_API RUNTYPE CreateIPOneImage_FlipRotateInstance(IPOneImageFlipRotate*& iponeimage_FlipRotatetool) {
	
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_FlipRotatetool = new IPOneImageFlipRotate();
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_FlipRotateInstance(IPOneImageFlipRotate *iponeimage_FlipRotatetool) {
	if (iponeimage_FlipRotatetool != nullptr) {
		delete iponeimage_FlipRotatetool;
	}
	iponeimage_FlipRotatetool = nullptr;
}

extern "C" DLL_API void SetParameters_FlipRotate(IPOneImageFlipRotate *iponeimage_FlipRotatetool, ParametersFlipRotate params) {
	iponeimage_FlipRotatetool->SetParametersFlipRotate(params);

}



extern "C" DLL_API int Run_IPOneImageFlipRotate(IPOneImageFlipRotate *iponeimage_FlipRotatetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_FlipRotatetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_FlipRotatetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_FlipRotatetool->RunIPOneImageFlipRotate(matimageInput, matimageresult);
	return flag0;
}




//【7】高斯采样器
extern "C" DLL_API RUNTYPE CreateIPOneImage_GaussSamplerInstance(IPOneImageGaussSampler*& iponeimage_GaussSamplertool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_GaussSamplertool = new IPOneImageGaussSampler();
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_GaussSamplerInstance(IPOneImageGaussSampler *iponeimage_GaussSamplertool) {
	if (iponeimage_GaussSamplertool != nullptr) {
		delete iponeimage_GaussSamplertool;
	}
	iponeimage_GaussSamplertool = nullptr;
}


extern "C" DLL_API void SetParameters_GaussSampler(IPOneImageGaussSampler *iponeimage_GaussSamplertool, ParametersGaussSampler params) {
	iponeimage_GaussSamplertool->SetParametersGaussSampler(params);
}



extern "C" DLL_API int Run_IPOneImageGaussSampler(IPOneImageGaussSampler *iponeimage_GaussSamplertool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_GaussSamplertool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_GaussSamplertool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_GaussSamplertool->RunIPOneImageGaussSampler(matimageInput, matimageresult);
	return flag0;
}




//【8】灰度形态调整
extern "C" DLL_API RUNTYPE CreateIPOneImage_GreyMorphologyInstance(IPOneImageGreyMorphology*& iponeimage_GreyMorphologytool) {


	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_GreyMorphologytool = new IPOneImageGreyMorphology();
	return res;
}


extern "C" DLL_API void DestroyIPOneImage_GreyMorphologyInstance(IPOneImageGreyMorphology *iponeimage_GreyMorphologytool) {
	if (iponeimage_GreyMorphologytool != nullptr) {
		delete iponeimage_GreyMorphologytool;
	}
	iponeimage_GreyMorphologytool = nullptr;
}

extern "C" DLL_API void SetParameters_GreyMorphology(IPOneImageGreyMorphology *iponeimage_GreyMorphologytool, ParametersGreyMorphology params) {
	iponeimage_GreyMorphologytool->SetParametersGreyMorphology(params);
}


extern "C" DLL_API int Run_IPOneImageGreyMorphology(IPOneImageGreyMorphology *iponeimage_GreyMorphologytool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_GreyMorphologytool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_GreyMorphologytool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_GreyMorphologytool->RunIPOneImageGreyMorphology(matimageInput, matimageresult);
	return flag0;
}




//【9】灰度形态调整n*m
extern "C" DLL_API RUNTYPE CreateIPOneImage_GreyMorphologyNxMInstance(IPOneImageGreyMorphologyNxM*& iponeimage_GreyMorphologyNxMtool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_GreyMorphologyNxMtool = new IPOneImageGreyMorphologyNxM();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_GreyMorphologyNxMInstance(IPOneImageGreyMorphologyNxM *iponeimage_GreyMorphologyNxMtool) {
	if (iponeimage_GreyMorphologyNxMtool != nullptr) {
		delete iponeimage_GreyMorphologyNxMtool;
	}
	iponeimage_GreyMorphologyNxMtool = nullptr;
}

extern "C" DLL_API void SetParameters_GreyMorphologyNxM(IPOneImageGreyMorphologyNxM *iponeimage_GreyMorphologyNxMtool, ParametersGreyMorphologyNxM params) {
	iponeimage_GreyMorphologyNxMtool->SetParametersGreyMorphologyNxM(params);
}


extern "C" DLL_API int Run_IPOneImageGreyMorphologyNxM(IPOneImageGreyMorphologyNxM *iponeimage_GreyMorphologyNxMtool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_GreyMorphologyNxMtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_GreyMorphologyNxMtool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_GreyMorphologyNxMtool->RunIPOneImageGreyMorphologyNxM(matimageInput, matimageresult);
	return flag0;
}




//【10】高通滤波器
extern "C" DLL_API RUNTYPE CreateIPOneImage_HighPassFilterInstance(IPOneImageHighPassFilter*& iponeimage_HighPassFiltertool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_HighPassFiltertool = new IPOneImageHighPassFilter();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_HighPassFilterInstance(IPOneImageHighPassFilter *iponeimage_HighPassFiltertool) {
	if (iponeimage_HighPassFiltertool != nullptr) {
		delete iponeimage_HighPassFiltertool;
	}
	iponeimage_HighPassFiltertool = nullptr;
}


extern "C" DLL_API void SetParameters_HighPassFilter(IPOneImageHighPassFilter *iponeimage_HighPassFiltertool, ParametersHighPassFilter params) {
	iponeimage_HighPassFiltertool->SetParametersHighPassFilter(params);
}


extern "C" DLL_API int Run_IPOneImageHighPassFilter(IPOneImageHighPassFilter *iponeimage_HighPassFiltertool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_HighPassFiltertool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_HighPassFiltertool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_HighPassFiltertool->RunIPOneImageHighPassFilter(matimageInput, matimageresult);
	return flag0;
}




//【11】中值3*3
extern "C" DLL_API RUNTYPE CreateIPOneImage_Median3x3Instance(IPOneImageMedian3x3*& iponeimage_Median3x3tool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Median3x3tool = new IPOneImageMedian3x3();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_Median3x3Instance(IPOneImageMedian3x3 *iponeimage_Median3x3tool) {
	if (iponeimage_Median3x3tool != nullptr) {
		delete iponeimage_Median3x3tool;
	}
	iponeimage_Median3x3tool = nullptr;
}


extern "C" DLL_API void SetParameters_Median3x3(IPOneImageMedian3x3 *iponeimage_Median3x3tool, ParametersMedian3x3 params) {
	iponeimage_Median3x3tool->SetParametersMedian3x3(params);
}



extern "C" DLL_API int Run_IPOneImageMedian3x3(IPOneImageMedian3x3 *iponeimage_Median3x3tool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Median3x3tool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Median3x3tool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Median3x3tool->RunIPOneImageMedian3x3(matimageInput, matimageresult);
	return flag0;
}




//【12】中值n*m
extern "C" DLL_API RUNTYPE CreateIPOneImage_MedianNxMInstance(IPOneImageMedianNxM*& iponeimage_MedianNxMtool) {


	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_MedianNxMtool = new IPOneImageMedianNxM();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_MedianNxMInstance(IPOneImageMedianNxM *iponeimage_MedianNxMtool) {
	if (iponeimage_MedianNxMtool != nullptr) {
		delete iponeimage_MedianNxMtool;
	}
	iponeimage_MedianNxMtool = nullptr;
}

extern "C" DLL_API void SetParameters_MedianNxM(IPOneImageMedianNxM *iponeimage_MedianNxMtool, ParametersMedianNxM params) {
	iponeimage_MedianNxMtool->SetParametersMedianNxM(params);
}


extern "C" DLL_API int Run_IPOneImageMedianNxM(IPOneImageMedianNxM *iponeimage_MedianNxMtool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_MedianNxMtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_MedianNxMtool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_MedianNxMtool->RunIPOneImageMedianNxM(matimageInput, matimageresult);
	return flag0;
}




//【13】乘常数
extern "C" DLL_API RUNTYPE CreateIPOneImage_MultiplyConstantInstance(IPOneImageMultiplyConstant*& iponeimage_MultiplyConstanttool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}	
	iponeimage_MultiplyConstanttool = new IPOneImageMultiplyConstant();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_MultiplyConstantInstance(IPOneImageMultiplyConstant *iponeimage_MultiplyConstanttool) {
	if (iponeimage_MultiplyConstanttool != nullptr) {
		delete iponeimage_MultiplyConstanttool;
	}
	iponeimage_MultiplyConstanttool = nullptr;
}


extern "C" DLL_API void SetParameters_MultiplyConstant(IPOneImageMultiplyConstant *iponeimage_MultiplyConstanttool, ParametersMultiplyConstant params) {
	iponeimage_MultiplyConstanttool->SetParametersMultiplyConstant(params);
}



extern "C" DLL_API int Run_IPOneImageMultiplyConstant(IPOneImageMultiplyConstant *iponeimage_MultiplyConstanttool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_MultiplyConstanttool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_MultiplyConstanttool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_MultiplyConstanttool->RunIPOneImageMultiplyConstant(matimageInput, matimageresult);
	return flag0;
}




//【14】丢失像素
extern "C" DLL_API RUNTYPE CreateIPOneImage_MissingPixelInstance(IPOneImageMissingPixel*& iponeimage_MissingPixeltool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_MissingPixeltool = new IPOneImageMissingPixel();
	return res;
}

extern "C" DLL_API void DestroyIPOneImage_MissingPixelInstance(IPOneImageMissingPixel *iponeimage_MissingPixeltool) {
	if (iponeimage_MissingPixeltool != nullptr) {
		delete iponeimage_MissingPixeltool;
	}
	iponeimage_MissingPixeltool = nullptr;
}


extern "C" DLL_API void SetParameters_MissingPixel(IPOneImageMissingPixel *iponeimage_MissingPixeltool, ParametersMissingPixel params) {
	iponeimage_MissingPixeltool->SetParametersMissingPixel(params);
}



extern "C" DLL_API int Run_IPOneImageMissingPixel(IPOneImageMissingPixel *iponeimage_MissingPixeltool, ccInsImage imageinput, ccInsImage imagemask, cv::Mat* outMat16grey, cv::Mat* outMat8grey) {

	cv::Mat& matimageresult16grey = *outMat16grey;
	cv::Mat& matimageresult8grey = *outMat8grey;
	//
	cv::Mat matimageInput, matimageMask;
	if (iponeimage_MissingPixeltool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
		matimageMask = transMyImagetoMat(imagemask);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_MissingPixeltool->maskrect.Trans()).clone();
		matimageMask = transMyImagetoMat(imagemask)(iponeimage_MissingPixeltool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_MissingPixeltool->RunIPOneImageMissingPixel(matimageInput, matimageMask, matimageresult16grey, matimageresult8grey);
	return flag0;
}




//【15】Pixelmap
extern "C" DLL_API RUNTYPE CreateIPOneImage_PixelMapInstance(IPOneImagePixelMap*& iponeimage_PixelMaptool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_PixelMaptool = new IPOneImagePixelMap();

	return res;
}

extern "C" DLL_API void DestroyIPOneImage_PixelMapInstance(IPOneImagePixelMap *iponeimage_PixelMaptool) {
	if (iponeimage_PixelMaptool != nullptr) {
		delete iponeimage_PixelMaptool;
	}
	iponeimage_PixelMaptool = nullptr;
}

extern "C" DLL_API void SetParameters_PixelMap(IPOneImagePixelMap *iponeimage_PixelMaptool, ParametersPixelMap params) {
	iponeimage_PixelMaptool->SetParametersPixelMap(params);
}

extern "C" DLL_API int IPOneImagePixelMap_CountMapGrey(IPOneImagePixelMap *iponeimage_PixelMaptool, int*& map,int& maplength) {
	vector<int> map_v;
	bool flag = iponeimage_PixelMaptool->IPOneImagePixelMap_CountMapGrey(map_v);
	//
	map = new int[map_v.size()];
	maplength = map_v.size();
	for (int i = 0; i < maplength;i++) {
		map[i] = map_v[i];
	}
	return flag;
}

extern "C" DLL_API int IPOneImagePixelMap_CountMapColor(IPOneImagePixelMap *iponeimage_PixelMaptool, int*& mapPlane0,  int& maplengthPlane0, int*& mapPlane1, int& maplengthPlane1, int*& mapPlane2, int& maplengthPlane2) {
	vector<int> map_vPlane0, map_vPlane1, map_vPlane2;
	bool flag = iponeimage_PixelMaptool->IPOneImagePixelMap_CountMapColor(map_vPlane0, map_vPlane1, map_vPlane2);
	//
	mapPlane0 = new int[map_vPlane0.size()];
	maplengthPlane0 = map_vPlane0.size();
	for (int i = 0; i < maplengthPlane0; i++) {
		mapPlane0[i] = map_vPlane0[i];
	}
	//
	mapPlane1 = new int[map_vPlane1.size()];
	maplengthPlane1 = map_vPlane1.size();
	for (int i = 0; i < maplengthPlane1; i++) {
		mapPlane1[i] = map_vPlane1[i];
	}
	//
	mapPlane2 = new int[map_vPlane2.size()];
	maplengthPlane2 = map_vPlane2.size();
	for (int i = 0; i < maplengthPlane2; i++) {
		mapPlane2[i] = map_vPlane2[i];
	}
	//
	return flag;
}

extern "C" DLL_API int Run_IPOneImagePixelMap(IPOneImagePixelMap *iponeimage_PixelMaptool, ccInsImage imageinput, cv::Mat* outMat,
	int* map, int maplength, int* mapPlane0, int maplengthPlane0, int* mapPlane1, int maplengthPlane1, int* mapPlane2, int maplengthPlane2) {
	vector<int> map_v(maplength);
	for (int i = 0; i < maplength; i++) {
		map_v[i] = map[i];
	}
	//
	vector<int> map_vPlane0(maplengthPlane0);
	for (int i = 0; i < maplengthPlane0; i++) {
		map_vPlane0[i] = mapPlane0[i];
	}
	//
	vector<int> map_vPlane1(maplengthPlane1);
	for (int i = 0; i < maplengthPlane1; i++) {
		map_vPlane1[i] = mapPlane1[i];
	}
	//
	vector<int> map_vPlane2(maplengthPlane2);
	for (int i = 0; i < maplengthPlane2; i++) {
		map_vPlane2[i] = mapPlane2[i];
	}
	//
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_PixelMaptool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_PixelMaptool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_PixelMaptool->RunIPOneImagePixelMap(matimageInput, matimageresult, map_v, map_vPlane0, map_vPlane1, map_vPlane2);
	return flag0;
}




//【16】量化
extern "C" DLL_API RUNTYPE CreateIPOneImage_QuantizeInstance(IPOneImageQuantize*& iponeimage_Quantizetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Quantizetool = new IPOneImageQuantize();

	return res;
}

extern "C" DLL_API void DestroyIPOneImage_QuantizeInstance(IPOneImageQuantize *iponeimage_Quantizetool) {
	if (iponeimage_Quantizetool != nullptr) {
		delete iponeimage_Quantizetool;
	}
	iponeimage_Quantizetool = nullptr;
}


extern "C" DLL_API void SetParameters_Quantize(IPOneImageQuantize *iponeimageQuantizetool, ParametersQuantize params) {
	iponeimageQuantizetool->SetParametersQuantize(params);
}


extern "C" DLL_API int Run_IPOneImageQuantize(IPOneImageQuantize *iponeimageQuantizetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimageQuantizetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimageQuantizetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimageQuantizetool->RunIPOneImageQuantize(matimageInput, matimageresult);
	return flag0;
}




//【17】采样卷积
extern "C" DLL_API RUNTYPE CreateIPOneImage_SampleConvolveInstance(IPOneImageSampleConvolve*& iponeimage_SampleConvolvetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_SampleConvolvetool = new IPOneImageSampleConvolve();

	return res;
}

extern "C" DLL_API void DestroyIPOneImage_SampleConvolveInstance(IPOneImageSampleConvolve *iponeimage_SampleConvolvetool) {
	if (iponeimage_SampleConvolvetool != nullptr) {
		delete iponeimage_SampleConvolvetool;
	}
	iponeimage_SampleConvolvetool = nullptr;
}



extern "C" DLL_API void SetParameters_SampleConvolve(IPOneImageSampleConvolve *iponeimage_SampleConvolvetool, ParametersSampleConvolve params) {
	iponeimage_SampleConvolvetool->SetParametersSampleConvolve(params);
}



extern "C" DLL_API bool GetKernalBySample(IPOneImageSampleConvolve *iponeimage_SampleConvolvetool, int Sample, int*& Kernal, int& KernalLength) {
	return iponeimage_SampleConvolvetool->GetKernalByKernalSize(floor(Sample)*2+1, Kernal, KernalLength);
}


extern "C" DLL_API bool GetKernalBySigma(IPOneImageSampleConvolve *iponeimage_SampleConvolvetool, double Sigma, int*& Kernal, int& KernalLength) {
	return iponeimage_SampleConvolvetool->GetKernalBySigma(Sigma, Kernal, KernalLength);
}



extern "C" DLL_API int Run_IPOneImageSampleConvolve(IPOneImageSampleConvolve *iponeimage_SampleConvolvetool, ccInsImage imageinput, cv::Mat* outMat, int* KernalX, int KernalXLength, int* KernalY, int KernalYLength) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_SampleConvolvetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_SampleConvolvetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_SampleConvolvetool->RunIPOneImageSampleConvolve(matimageInput, matimageresult,  KernalX,  KernalXLength, KernalY,  KernalYLength);
	return flag0;
}




//【18】二次采样器
extern "C" DLL_API RUNTYPE CreateIPOneImage_SubSamplerInstance(IPOneImageSubSampler*& iponeimage_SubSamplertool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_SubSamplertool = new IPOneImageSubSampler();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_SubSamplerInstance(IPOneImageSubSampler *iponeimage_SubSamplertool) {
	if (iponeimage_SubSamplertool != nullptr) {
		delete iponeimage_SubSamplertool;
	}
	iponeimage_SubSamplertool = nullptr;
}


extern "C" DLL_API void SetParameters_SubSampler(IPOneImageSubSampler *iponeimage_SubSamplertool, ParametersSubSampler params) {
	iponeimage_SubSamplertool->SetParametersSubSampler(params);
}


extern "C" DLL_API int Run_IPOneImageSubSampler(IPOneImageSubSampler *iponeimage_SubSamplertool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_SubSamplertool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_SubSamplertool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_SubSamplertool->RunIPOneImageSubSampler(matimageInput, matimageresult);
	return flag0;
}







////////////////////////////////////////////////////////////////////////////////////////////////////////【4】Ins独有算子
//【1】图像反转
extern "C" DLL_API RUNTYPE CreateIPOneImage_InvertInstance(IPOneImageInvert*& iponeimage_Inverttool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Inverttool = new IPOneImageInvert();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_InvertInstance(IPOneImageInvert *iponeimage_Inverttool) {
	if (iponeimage_Inverttool != nullptr) {
		delete iponeimage_Inverttool;
	}
	iponeimage_Inverttool = nullptr;
}


extern "C" DLL_API void SetParameters_Invert(IPOneImageInvert *iponeimageInverttool, ParametersInvert params) {
	iponeimageInverttool->SetParametersInvert(params);
}



extern "C" DLL_API int Run_IPOneImageInvert(IPOneImageInvert *iponeimageInverttool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimageInverttool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimageInverttool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimageInverttool->RunIPOneImageInvert(matimageInput, matimageresult);
	return flag0;
}



//【2】边缘增强
extern "C" DLL_API RUNTYPE CreateIPOneImage_EdgeEnhanceInstance(IPOneImageEdgeEnhance*& iponeimage_EdgeEnhancetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_EdgeEnhancetool = new IPOneImageEdgeEnhance();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_EdgeEnhanceInstance(IPOneImageEdgeEnhance *iponeimage_EdgeEnhancetool) {
	if (iponeimage_EdgeEnhancetool != nullptr) {
		delete iponeimage_EdgeEnhancetool;
	}
	iponeimage_EdgeEnhancetool = nullptr;
}


extern "C" DLL_API void SetParameters_EdgeEnhance(IPOneImageEdgeEnhance *iponeimage_EdgeEnhancetool, ParametersEdgeEnhance params) {
	iponeimage_EdgeEnhancetool->SetParametersEdgeEnhance(params);
}



extern "C" DLL_API int Run_IPOneImageEdgeEnhance(IPOneImageEdgeEnhance *iponeimage_EdgeEnhancetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_EdgeEnhancetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_EdgeEnhancetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_EdgeEnhancetool->RunIPOneImageEdgeEnhance(matimageInput, matimageresult);
	return flag0;
}



//【3】
extern "C" DLL_API RUNTYPE CreateIPOneImage_ResizeInstance(IPOneImageResize*& iponeimage_Resizetool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Resizetool = new IPOneImageResize();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_ResizeInstance(IPOneImageResize *iponeimage_Resizetool) {
	if (iponeimage_Resizetool != nullptr) {
		delete iponeimage_Resizetool;
	}
	iponeimage_Resizetool = nullptr;
}



extern "C" DLL_API void SetParameters_Resize(IPOneImageResize *iponeimage_Resizetool, ParametersResize params) {
	iponeimage_Resizetool->SetParametersResize(params);
}



extern "C" DLL_API int Run_IPOneImageResize(IPOneImageResize *iponeimage_Resizetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Resizetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Resizetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Resizetool->RunIPOneImageResize(matimageInput, matimageresult);
	return flag0;
}


extern "C" DLL_API int Run_IPOneImageResize_16range(IPOneImageResize *iponeimage_Resizetool, ccInsImage imageinput, ccInsImage imagemask, 
	cv::Mat* outMat, cv::Mat* outMatmask) {
	cv::Mat& matimageresult = *outMat;
	cv::Mat& matimageresultmask = *outMatmask;
	//
	cv::Mat matimageInput;
	cv::Mat matimageInputMask;
	if (iponeimage_Resizetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
		matimageInputMask = transMyImagetoMat(imagemask);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Resizetool->maskrect.Trans()).clone();
		matimageInputMask = transMyImagetoMat(imagemask)(iponeimage_Resizetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Resizetool->RunIPOneImageResize_16range(matimageInput, matimageInputMask, matimageresult, matimageresultmask);
	return flag0;
}




//【4】
extern "C" DLL_API RUNTYPE CreateIPOneImage_FlipInstance(IPOneImageFlip*& iponeimage_Fliptool) {


	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Fliptool = new IPOneImageFlip();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_FlipInstance(IPOneImageFlip *iponeimage_Fliptool) {
	if (iponeimage_Fliptool != nullptr) {
		delete iponeimage_Fliptool;
	}
	iponeimage_Fliptool = nullptr;
}


extern "C" DLL_API void SetParameters_Flip(IPOneImageFlip *iponeimage_Fliptool, ParametersFlip params) {
	iponeimage_Fliptool->SetParametersFlip(params);
}



extern "C" DLL_API int Run_IPOneImageFlip(IPOneImageFlip *iponeimage_Fliptool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Fliptool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Fliptool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Fliptool->RunIPOneImageFlip(matimageInput, matimageresult);
	return flag0;
}



//【5】
extern "C" DLL_API RUNTYPE CreateIPOneImage_RotateInstance(IPOneImageRotate*& iponeimage_Rotatetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Rotatetool = new IPOneImageRotate();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_RotateInstance(IPOneImageRotate *iponeimage_Rotatetool) {
	if (iponeimage_Rotatetool != nullptr) {
		delete iponeimage_Rotatetool;
	}
	iponeimage_Rotatetool = nullptr;
}


extern "C" DLL_API void SetParameters_Rotate(IPOneImageRotate *iponeimage_Rotatetool, ParametersRotate params) {
	iponeimage_Rotatetool->SetParametersRotate(params);
}



extern "C" DLL_API int Run_IPOneImageRotate(IPOneImageRotate *iponeimage_Rotatetool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_Rotatetool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_Rotatetool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_Rotatetool->RunIPOneImageRotate(matimageInput, matimageresult);
	return flag0;
}






//【5】
extern "C" DLL_API RUNTYPE CreateIPOneImage_Filter3dInstance(IPOneImageFilter3d*& iponeimage_Filter3dtool) {

	RUNTYPE res = LicenseChecker::Have3DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Filter3dtool = new IPOneImageFilter3d();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_Filter3dInstance(IPOneImageFilter3d *iponeimage_Filter3dtool) {
	if (iponeimage_Filter3dtool != nullptr) {
		delete iponeimage_Filter3dtool;
	}
	iponeimage_Filter3dtool = nullptr;
}


extern "C" DLL_API void SetParameters_Filter3d(IPOneImageFilter3d *iponeimage_Filter3dtool, ParametersFilter3d params) {
	iponeimage_Filter3dtool->SetParametersFilter3d(params);
}



extern "C" DLL_API int Run_IPOneImageFilter3d(IPOneImageFilter3d *iponeimage_Filter3dtool, ccInsImage imageinput, ccInsImage imagemask, cv::Mat* outMatresult, cv::Mat* outMatmaskresult) {
	cv::Mat& matimageresult = *outMatresult;
	cv::Mat& matimageresultmask = *outMatmaskresult;
	//
	cv::Mat matimageInput, matimageInputmask;
	matimageInput = transMyImagetoMat(imageinput);
	matimageInputmask = transMyImagetoMat(imagemask);
	//
	bool flag0 = iponeimage_Filter3dtool->RunIPOneImageFilter3d(matimageInput, matimageInputmask, matimageresult, matimageresultmask);
	return flag0;
}








//【5】
extern "C" DLL_API RUNTYPE CreateIPOneImage_Fill3dInstance(IPOneImageFill3d*& iponeimage_Fill3dtool) {

	RUNTYPE res = LicenseChecker::Have3DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_Fill3dtool = new IPOneImageFill3d();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_Fill3dInstance(IPOneImageFill3d *iponeimage_Fill3dtool) {
	if (iponeimage_Fill3dtool != nullptr) {
		delete iponeimage_Fill3dtool;
	}
	iponeimage_Fill3dtool = nullptr;
}


extern "C" DLL_API void SetParameters_Fill3d(IPOneImageFill3d *iponeimage_Fill3dtool, ParametersFill3d params) {
	iponeimage_Fill3dtool->SetParametersFill3d(params);
}



extern "C" DLL_API int Run_IPOneImageFill3d(IPOneImageFill3d *iponeimage_Fill3dtool, ccInsImage imageinput, ccInsImage imagemask, cv::Mat* outMatresult, cv::Mat* outMatmaskresult) {
	cv::Mat& matimageresult = *outMatresult;
	cv::Mat& matimageresultmask = *outMatmaskresult;
	//
	cv::Mat matimageInput, matimageInputmask;
	matimageInput = transMyImagetoMat(imageinput);
	matimageInputmask = transMyImagetoMat(imagemask);
	//
	bool flag0 = iponeimage_Fill3dtool->RunIPOneImageFill3d(matimageInput, matimageInputmask, matimageresult, matimageresultmask);
	return flag0;
}











//【5】
extern "C" DLL_API RUNTYPE CreateIPOneImage_GuidedFilterInstance(IPOneImageGuidedFilter*& iponeimage_GuidedFiltertool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_GuidedFiltertool = new IPOneImageGuidedFilter();

	return res;
}


extern "C" DLL_API void DestroyIPOneImage_GuidedFilterInstance(IPOneImageGuidedFilter *iponeimage_GuidedFiltertool) {
	if (iponeimage_GuidedFiltertool != nullptr) {
		delete iponeimage_GuidedFiltertool;
	}
	iponeimage_GuidedFiltertool = nullptr;
}


extern "C" DLL_API void SetParameters_GuidedFilter(IPOneImageGuidedFilter *iponeimage_GuidedFiltertool, ParametersGuidedFilter params) {
	iponeimage_GuidedFiltertool->SetParametersGuidedFilter(params);
}



extern "C" DLL_API int Run_IPOneImageGuidedFilter(IPOneImageGuidedFilter *iponeimage_GuidedFiltertool, ccInsImage imageinput,  cv::Mat* outMatresult) {
	cv::Mat& matimageresult = *outMatresult;
	//
	cv::Mat matimageInput;
	matimageInput = transMyImagetoMat(imageinput);
	//
	bool flag0 = iponeimage_GuidedFiltertool->RunIPOneImageGuidedFilter(matimageInput, matimageresult);
	return flag0;
}




//【12】找第nn*m
extern "C" DLL_API RUNTYPE CreateIPOneImage_FindNNxMInstance(IPOneImageFindNNxM*& iponeimage_FindNNxMtool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	iponeimage_FindNNxMtool = new IPOneImageFindNNxM();

	return res;
}

extern "C" DLL_API void DestroyIPOneImage_FindNNxMInstance(IPOneImageFindNNxM *iponeimage_FindNNxMtool) {
	if (iponeimage_FindNNxMtool != nullptr) {
		delete iponeimage_FindNNxMtool;
	}
	iponeimage_FindNNxMtool = nullptr;
}

extern "C" DLL_API void SetParameters_FindNNxM(IPOneImageFindNNxM *iponeimage_FindNNxMtool, ParametersFindNNxM params) {
	iponeimage_FindNNxMtool->SetParametersFindNNxM(params);
}


extern "C" DLL_API int Run_IPOneImageFindNNxM(IPOneImageFindNNxM *iponeimage_FindNNxMtool, ccInsImage imageinput, cv::Mat* outMat) {
	cv::Mat& matimageresult = *outMat;
	//
	cv::Mat matimageInput;
	if (iponeimage_FindNNxMtool->flagMask == 0) {
		matimageInput = transMyImagetoMat(imageinput);
	}
	else {
		matimageInput = transMyImagetoMat(imageinput)(iponeimage_FindNNxMtool->maskrect.Trans()).clone();
	}
	//
	bool flag0 = iponeimage_FindNNxMtool->RunIPOneImageFindNNxM(matimageInput, matimageresult);
	return flag0;
}
