#pragma once
#include"pch.h"
#include"Ins3dAssist.h"
#include"LicenseChecker.h"

#define _CRT_SECURE_NO_WARNINGS
#define INS3DPROCESSING_EXPORTS
#ifdef INS3DPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif



extern "C" DLL_API RUNTYPE CreateIns3DAssistInstance(Ins3dAssist *& ins3dassisttool) {
	RUNTYPE res = LicenseChecker::Have3DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	ins3dassisttool = new Ins3dAssist();
	//
	return res;
}


extern "C" DLL_API void DestroyIns3DAssistInstance(Ins3dAssist *ins3dassisttool) {
	if (ins3dassisttool != nullptr) {
		delete ins3dassisttool;
	}
	ins3dassisttool = nullptr;
}




///////////////////////////////【1】cutregion

extern "C" DLL_API bool Run_16RangeImage_Cut(Ins3dAssist *ins3dassisttool, ccInsImage imageinput, ccInsImage imagemask, ccInsRectangle rect, cv::Mat* outMatinput, cv::Mat* outMatmask, double& offsetx, double& offsety) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imagemask);

	//
	cv::Mat& matimageinputresult = *outMatinput;
	cv::Mat& matimagemaskresult = *outMatmask;

	bool flag0 = ins3dassisttool->RunCutRegion_Rectangle(matimageInput, matimageMask, matimageinputresult, matimagemaskresult, cv::Rect(rect.X, rect.Y, rect.Width, rect.Height),  offsetx, offsety);
	//
	return flag0;
}





extern "C" DLL_API bool Run_16RangeImage_Cut_RotatedRect_Standard(Ins3dAssist *ins3dassisttool, ccInsImage imageinput, ccInsImage imagemask,
	ccInsRotatedRect rect,int GrayvalFilled  , cv::Mat* outMatinput, cv::Mat* outMatmask, double& offsetx, double& offsety) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imagemask);
	//
	cv::Mat& matimageinputresult = *outMatinput;
	cv::Mat& matimagemaskresult = *outMatmask;
	//
	cv::RotatedRect rotatedrect;
	rotatedrect.center.x = rect.CenterX;
	rotatedrect.center.y = rect.CenterY;
	rotatedrect.size.width = rect.SideXLength;
	rotatedrect.size.height = rect.SideYLength;
	rotatedrect.angle = RAD2DEG(rect.Rotation);
	//
	bool flag0 = ins3dassisttool->RunCutRegion_RotatedRect_Standard(matimageInput, matimageMask, matimageinputresult, matimagemaskresult, rotatedrect, GrayvalFilled, offsetx, offsety);
	//
	return flag0;
}






extern "C" DLL_API bool Run_16RangeImage_Cut_RotatedRect_Fast(Ins3dAssist *ins3dassisttool, ccInsImage imageinput, ccInsImage imagemask, 
	ccInsRotatedRect rect, int GrayvalFilled, cv::Mat* outMatinput, cv::Mat* outMatmask, double& offsetx, double& offsety) {


	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imagemask);
	//
	cv::Mat& matimageinputresult = *outMatinput;
	cv::Mat& matimagemaskresult = *outMatmask;
	//
	cv::RotatedRect rotatedrect;
	rotatedrect.center.x = rect.CenterX;
	rotatedrect.center.y = rect.CenterY;
	rotatedrect.size.width = rect.SideXLength;
	rotatedrect.size.height = rect.SideYLength;
	rotatedrect.angle = RAD2DEG(rect.Rotation);
	//
	bool flag0 = ins3dassisttool->RunCutRegion_RotatedRect_Fast(matimageInput, matimageMask, matimageinputresult, matimagemaskresult, rotatedrect, GrayvalFilled, offsetx, offsety);
	//
	return flag0;
}













///////////////////////////////【2】drawprofile

extern "C" DLL_API bool DrawProfileImage(Ins3dAssist *ins3dassisttool, ccInsLineSegment* linesegments, int* linesegmentnums, int nums,int thickness, cv::Mat* outMatinput,
	float originx, float originy,int extendx, int extendy) {
	int index = 0;
	vector<vector<InsLineSegment>> segments(nums);
	vector<cv::Point2f> points;
	for (int i = 0; i < nums; i++) {
		int length = linesegmentnums[i];
		//
		segments[i].resize(length);
		for (int j = 0; j < length;j++) {
			points.emplace_back(linesegments[index].StartX, linesegments[index].StartY);
			points.emplace_back(linesegments[index].EndX, linesegments[index].EndY);
			//
			segments[i][j] = InsLineSegment(linesegments[index].StartX, linesegments[index].StartY, linesegments[index].EndX, linesegments[index].EndY);
			index++;
		}
	}
	//
	cv::Rect bounding = boundingRect(points);
	int height = ceil(bounding.y + bounding.height)+ thickness- round(originy)+ extendy;
	int width = ceil(bounding.x + bounding.width) + thickness+ extendx;
	cv::Point2f origin(round(originx), round(originy));

	cv::Mat& matimageresult = *outMatinput;
	matimageresult = cv::Mat(height,width,CV_8UC1, cv::Scalar(0));

	for (int i = 0; i < nums; i++) {
		for (int j = 0; j < segments[i].size(); j++) {
			cv::line(matimageresult, cv::Point2f(segments[i][j].start.x, segments[i][j].start.y)- origin, cv::Point2f(segments[i][j].end.x, segments[i][j].end.y) - origin,255, thickness);
		}
	}

	cv::flip(matimageresult, matimageresult,0);
	return true;
}
