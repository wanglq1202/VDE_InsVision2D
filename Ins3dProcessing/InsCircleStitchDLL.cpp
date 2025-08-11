#include "pch.h"
#include "InsCircleStitch.h"



#define _CRT_SECURE_NO_WARNINGS
#define INS3DPROCESSING_EXPORTS
#ifdef INS3DPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif





DLL_API void CreateCircleStitchInstance(CircleStitch3D *& tool) {
	tool = new CircleStitch3D();
}


DLL_API void DestroyCircleStitchInstance(CircleStitch3D * tool) {
	if (tool != NULL)
		delete tool;
}




DLL_API void SetCircleStitchParameters(CircleStitch3D * tool, ccInsImage* imageInput_, ccInsImage* imageMask_, double* angles_, int imageinputnums, double resolution_x, double resolution_z)
{
	vector<cv::Mat> inputimages;
	vector<cv::Mat> inputmasks;
	vector<double> angles;
	for (int i = 0; i < imageinputnums; i++) {
		inputimages.push_back(transMyImagetoMat(imageInput_[i]));
		inputmasks.push_back(transMyImagetoMat(imageMask_[i]));
		angles.push_back(angles_[i]);
	}
	tool->setparameters(inputimages, inputmasks, angles, resolution_x, resolution_z);
}



DLL_API void RunCircleStitchTool(CircleStitch3D * tool, ccInsLineSegment*& linesegments, int*& linesegmentnums, int& nums)
{
	vector<vector<InsLineSegment>> profile;
	tool->Run(profile);
	//
	nums = profile.size();
	//
	int segmentnum = 0;
	linesegmentnums = new int[nums];
	for (int i = 0; i < profile.size();i++) {
		linesegmentnums[i] = profile[i].size();
		segmentnum+= profile[i].size();
	}
	//
	linesegments = new ccInsLineSegment[segmentnum];
	int index = 0;
	for (int i = 0; i < profile.size(); i++) {
		for (int j = 0; j < profile[i].size(); j++) {
			linesegments[index].StartX = profile[i][j].start.x;
			linesegments[index].StartY = profile[i][j].start.y;
			linesegments[index].EndX = profile[i][j].end.x;
			linesegments[index].EndY = profile[i][j].end.y;
			index++;
		}
	}
	return;
}





DLL_API void DeleteCircleStitchResult(ccInsLineSegment* linesegments, int* linesegmentnums)
{
	if (linesegments != NULL) {
		delete linesegments;
	}
	linesegments = nullptr;
	if (linesegmentnums != NULL) {
		delete linesegmentnums;
	}
	linesegmentnums = nullptr;
}