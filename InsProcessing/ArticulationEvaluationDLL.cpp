#include"pch.h"
#include"ArticulationEvaluation.h"
#include"LicenseChecker.h"


#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif





extern "C" DLL_API RUNTYPE CreateArticulationEvaluationTool(ArticulationEvaluationTool *& articulationevaluationTool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	articulationevaluationTool = new ArticulationEvaluationTool();
	//
	return res;
}



extern "C" DLL_API void DestroyArticulationEvaluationTool(ArticulationEvaluationTool *articulationevaluationTool) {
	if (articulationevaluationTool != NULL) {
		delete articulationevaluationTool;
	}
	articulationevaluationTool = nullptr;
}




extern "C" DLL_API int RunArticulationEvaluationTool(ArticulationEvaluationTool *articulationevaluationTool, cv::Mat& InputImage, int typeflag, double& score) {
	return articulationevaluationTool->Run(InputImage, typeflag, score);
}

