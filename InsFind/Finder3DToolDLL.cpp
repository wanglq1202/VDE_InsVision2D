#include"pch.h"
#include "MetrologyLineIns3D.h"
#include "FunctionBase.h"
#include <iostream>
#include <windows.h>
#include"LicenseChecker.h"

#include <fstream>
//std::ofstream logFile;



#define _CRT_SECURE_NO_WARNINGS
#define DLL_EXPORTS
#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




//【1】3dfindline

DLL_API RUNTYPE CreateFindLine3DInsInstance(MetrologyLine3DIns *& findlinetoolIns) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	findlinetoolIns = new MetrologyLine3DIns();
	//
	return res;

}


DLL_API void DestroyFindLine3DInsInstance(MetrologyLine3DIns * findlinetoolIns) {
	if (findlinetoolIns != NULL)
		delete findlinetoolIns;
}

DLL_API bool SetFindLine3DInsParameters(MetrologyLine3DIns * findlinetool, ParamNamesFindLine3D_Ins inParams)
{
	bool flag = findlinetool->set_parameters(inParams);
	return flag;
}



DLL_API bool SetImageFindLine3D(MetrologyLine3DIns * findlinetool, ccInsImage inputimage, ccInsImage inputmaskimage) {
	//
	cv::Mat inputimagemat = cv::Mat(inputimage.height, inputimage.width, CV_16UC1, inputimage.data, inputimage.stride);
	cv::Mat inputmaskimagemat = cv::Mat(inputmaskimage.height, inputmaskimage.width, CV_8UC1, inputmaskimage.data, inputmaskimage.stride);
	//
	return findlinetool->set_image(inputimagemat, inputmaskimagemat);
}


DLL_API bool SetPlaneFindLine3D(MetrologyLine3DIns * findlinetool, ccInsPlane3D& ccinputplane) {
	InsPlane3D inputplane(cv::Point3d(ccinputplane.NormalX, ccinputplane.NormalY, ccinputplane.NormalZ), ccinputplane.D);
	return  findlinetool->set_plane(inputplane);
}


DLL_API bool SetLineFindLine3D(MetrologyLine3DIns * findlinetool, ccInsLineSegment InputLine) {
	InsLineSegment segmentInsLineSegment(InputLine.StartX, InputLine.StartY, InputLine.EndX, InputLine.EndY);
	return findlinetool->set_line(segmentInsLineSegment);
}


DLL_API bool SetPointsFindLine3D(MetrologyLine3DIns * findlinetool, cv::Point2d* inputpoints,int inputpointsnum) {
	vector<cv::Point2d> inputpoints_v(inputpointsnum);
	for (int i = 0; i < inputpointsnum;i++) {
		inputpoints_v[i] = inputpoints[i];
	}
	return findlinetool->set_points(inputpoints_v);
}





DLL_API bool RunFindLine3DTool(MetrologyLine3DIns * findlinetool,ccInsLine3D& cclineresult) {
	InsLine3D lineresult;
	int flag = findlinetool->run(lineresult);
	if (flag) {
		cclineresult. StartX = lineresult.start.x;
		cclineresult.StartY = lineresult.start.y;
		cclineresult.StartZ = lineresult.start.z;
		cclineresult.DirectionX = lineresult.direction.x;
		cclineresult.DirectionY = lineresult.direction.y;
		cclineresult.DirectionZ = lineresult.direction.z;
		return true;
	}
	else {
		return false;
	}
}