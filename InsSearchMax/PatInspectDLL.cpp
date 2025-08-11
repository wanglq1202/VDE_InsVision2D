#include"pch.h"
#include"PatInspect.h"
#include"LicenseChecker.h"


#ifdef INSSEARCHMAX_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif




extern "C" DLL_API RUNTYPE CreatePatInspectInstance(PatInspect *& tool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	tool = new PatInspect();

	return res;
}




extern "C" DLL_API  void DestroyPatInspectInstance(PatInspect *tool) {
	if (tool != NULL)
		delete tool;
}



//
extern "C" DLL_API  void SetParameterPatInspect_Train(PatInspect *tool, ParamNamesPatInspect_Train ParamName) {
	tool->SetParameter_Train(ParamName);
}



extern "C" DLL_API  void SetParameterPatInspect_Run(PatInspect *tool, ParamNamesPatInspect_Run ParamName) {
	tool->SetParameter_Run(ParamName);
}





//
extern "C" DLL_API  bool TrainNewPattern_PatInspect(PatInspect *tool, cv::Mat* ImageTrain, cv::Mat* ImageMask, ccInsAffinedRect ROI, int ROIMode) {
	return tool->TrainNewPattern(*ImageTrain, *ImageMask, ROI, ROIMode);
}


extern "C" DLL_API  int TrainAddPattern_PatInspect(PatInspect *tool, cv::Mat* ImageTrain, PosePatInspect pose, int DoneNums, ccInsAffinedRect ROI, int ROIMode) {
	return tool->TrainAddPattern(*ImageTrain, pose, DoneNums, ROI, ROIMode);
}

extern "C" DLL_API  void ClearPattern_PatInspect(PatInspect *tool) {
	tool->ClearPattern();
}

extern "C" DLL_API  int RunMatch_PatInspect(PatInspect *tool, cv::Mat* ImageRun, PosePatInspect pose, ccInsAffinedRect ROI, int ROIMode) {
	return tool->RunMatch(*ImageRun, pose, ROI, ROIMode);
}


extern "C" DLL_API  void GetTrainedPatternImage_PatInspect(PatInspect *tool, cv::Mat* TrainedPatternImage) {
	TrainedPatternImage = &tool->TrainedPatternImage;
}

extern "C" DLL_API  void GetTrainedThresholdImage_PatInspect(PatInspect *tool, cv::Mat* TrainedThresholdImage) {
	TrainedThresholdImage = &tool->TrainedThresholdImage;
}


extern "C" DLL_API  void GetMatchImageNormalized_PatInspect(PatInspect *tool, cv::Mat* MatchImageNormalized) {
	MatchImageNormalized = &tool->MatchImageNormalized;
}

extern "C" DLL_API  void GetMatchImage_mask_PatInspect(PatInspect *tool, cv::Mat* MatchImage_mask) {
	MatchImage_mask = &tool->MatchImage_mask;
}



extern "C" DLL_API  void GetDifferenceImageAbsolute_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageAbsolute) {
	DifferenceImageAbsolute = &tool->DifferenceImageAbsolute;
}

extern "C" DLL_API  void GetDifferenceImageBrighter_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageBrighter) {
	DifferenceImageBrighter = &tool->DifferenceImageBrighter;
}

extern "C" DLL_API  void GetDifferenceImageDarker_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageDarker) {
	DifferenceImageDarker = &tool->DifferenceImageDarker;
}

extern "C" DLL_API  void GetDifferenceImageRawAbsolute_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageRawAbsolute) {
	DifferenceImageRawAbsolute = &tool->DifferenceImageRawAbsolute;
}

extern "C" DLL_API  void GetDifferenceImageRawBrighter_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageRawBrighter) {
	DifferenceImageRawBrighter = &tool->DifferenceImageRawBrighter;
}

extern "C" DLL_API  void GetDifferenceImageRawDarker_PatInspect(PatInspect *tool, cv::Mat* DifferenceImageRawDarker) {
	DifferenceImageRawDarker = &tool->DifferenceImageRawDarker;
}