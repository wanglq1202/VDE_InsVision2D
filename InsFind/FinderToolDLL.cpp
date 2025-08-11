#include"pch.h"
#include "FinderToolDLL.h"
#include "FunctionBase.h"
//#include "InsTransform.h"

#include <iostream>
#include <windows.h>

#include <fstream>
//std::ofstream logFile;








BOOL APIENTRY DllMain(HMODULE hModule,
	DWORD  ul_reason_for_call,
	LPVOID lpReserved
)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		//// 打开日志文件
		//logFile.open("D:/uncalibration2.5testimage/dll_log.txt", std::ios::out | std::ios::app);
		//if (!logFile) {
		//	return FALSE;
		//}
		//logFile << "DLL loaded." << std::endl;
		break;
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		// 写入卸载消息并关闭日志文件
		//logFile.close();
		break;
	}
	return TRUE;
}








//【1】caliper
DLL_API RUNTYPE CreateCaliperInsInstance(CCalipers_Ins *& ccalipergraphic) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	ccalipergraphic = new CCalipers_Ins();
	//
	return res;
}


DLL_API void DestroyCaliperInsInstance(CCalipers_Ins * ccalipergraphic) {
	if (ccalipergraphic != NULL)
		delete ccalipergraphic;
}



//[c#接口]
DLL_API bool SetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ParamNamesCaliper_Ins inParams, cv::Vec6d& inRegions)
{
	bool flag = ccalipergraphic->set_parameters(inParams, inRegions[0], inRegions[1], inRegions[2], inRegions[3], inRegions[4]);
	return flag;
}

DLL_API void RunCaliperInsTool(CCalipers_Ins * ccalipergraphic, cv::Mat* inImage, ccInsCaliperResult* outResultPtr)
{
	ccInsCaliperResult& outResult = *outResultPtr;

	cv::Mat& ImageInput = *inImage;
	ccalipergraphic->run(ImageInput);


	//【结果传出】
	//[1]投影信息
	auto& ProjectionValues = *outResult.ProjectionValues;
	ProjectionValues = cv::Mat(2, ccalipergraphic->ProjectionFilteredValues.size(),CV_64FC1);
	for (int i = 0; i < ProjectionValues.cols; i++) {
		ProjectionValues.at<double>(0, i) = ccalipergraphic->ProjectionFilteredValues[i];
		ProjectionValues.at<double>(1, i) = ccalipergraphic->GradientValues[i];
	}
	//[2]全部取点位置信息
	auto& AllEdges = *outResult.AllEdges;
	AllEdges = cv::Mat(ccalipergraphic->EdgePointsAll.size(), 6,  CV_64FC1);
	for (int i = 0; i < AllEdges.rows; i++) {
		AllEdges.at<double>(i, 0) = ccalipergraphic->EdgePointsAll[i].x;
		AllEdges.at<double>(i, 1) = ccalipergraphic->EdgePointsAll[i].y;
		AllEdges.at<double>(i, 2) = ccalipergraphic->ContrastsAll[i];
		AllEdges.at<double>(i, 3) = ccalipergraphic->PositionsAll[i];
		AllEdges.at<double>(i, 4) = ccalipergraphic->PositionXsAll[i];
		AllEdges.at<double>(i, 5) = ccalipergraphic->PositionYsAll[i];
	}
	//[3]计分函数相关
	int numResults;
	if (ccalipergraphic->m_nIfEdgePair == 0) {
		numResults = ccalipergraphic->EdgePointsAll.size();
	}
	else {
		numResults = ccalipergraphic->EdgePairs.size();
	}
	//
	auto& AllScoresInfo = *outResult.AllScoresInfo;
	if (ccalipergraphic->EachScoresAll.size()>0) {
		AllScoresInfo = cv::Mat(numResults, ccalipergraphic->EachScoresAll[0].size() + 2, CV_64FC1);
		for (int i = 0; i < numResults; i++) {
			//
			AllScoresInfo.at<double>(i, 0) = ccalipergraphic->IfEdgeSelected[i];
			AllScoresInfo.at<double>(i, 1) = ccalipergraphic->ScoresAll[i];
			//
			for (int j = 2; j < AllScoresInfo.cols; j++) {
				AllScoresInfo.at<double>(i, j) = ccalipergraphic->EachScoresAll[i][j - 2];
			}
		}
	}
	else {
		AllScoresInfo = cv::Mat(0, 0, CV_64FC1);
	}
	//[4]边缘对特有信息
	if (ccalipergraphic->m_nIfEdgePair == 1) {
		auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
		AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
		//
		for (int i = 0; i < numResults; i++) {
			//
			AllPairEdgeInfos.at<double>(i, 0) = ccalipergraphic->EdgePairs[i].distance;
			//
			AllPairEdgeInfos.at<double>(i, 1) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge0;
			AllPairEdgeInfos.at<double>(i, 2) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge1;
			AllPairEdgeInfos.at<double>(i, 3) = ccalipergraphic->EdgePairs[i].center.x;
			AllPairEdgeInfos.at<double>(i, 4) = ccalipergraphic->EdgePairs[i].center.y;
		}
	}
	//[5]其他
	outResult.Distances = -1;
	outResult.Flag = -1;
	//
	return;
}


DLL_API void RunCaliperInsTool_mappingc(CCalipers_Ins * ccalipergraphic, cv::Mat* inImage, ccInsCaliperResult* outResultPtr,
	double  matrixtransform00,double  matrixtransform01,double  matrixtransform10, double matrixtransform11,
	double translationX,double translationY)
{
	ccInsCaliperResult& outResult = *outResultPtr;

	cv::Mat& ImageInput = *inImage;
	ccalipergraphic->run(ImageInput);


	//【结果传出】
	//[1]投影信息
	auto& ProjectionValues = *outResult.ProjectionValues;
	ProjectionValues = cv::Mat(2, ccalipergraphic->ProjectionFilteredValues.size(), CV_64FC1);
	for (int i = 0; i < ProjectionValues.cols; i++) {
		ProjectionValues.at<double>(0, i) = ccalipergraphic->ProjectionFilteredValues[i];
		ProjectionValues.at<double>(1, i) = ccalipergraphic->GradientValues[i];
	}
	//[2]全部取点位置信息
	auto& AllEdges = *outResult.AllEdges;
	AllEdges = cv::Mat(ccalipergraphic->EdgePointsAll.size(), 6, CV_64FC1);
	for (int i = 0; i < AllEdges.rows; i++) {
		double inputPointx = ccalipergraphic->EdgePointsAll[i].x;
		double inputPointy = ccalipergraphic->EdgePointsAll[i].y;
		AllEdges.at<double>(i, 0) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
		AllEdges.at<double>(i, 1) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
		//
		AllEdges.at<double>(i, 2) = ccalipergraphic->ContrastsAll[i];
		AllEdges.at<double>(i, 4) = ccalipergraphic->PositionXsAll[i];
		AllEdges.at<double>(i, 5) = ccalipergraphic->PositionYsAll[i];
		//
		//AllEdges.at<double>(i, 3) = ccalipergraphic->PositionsAll[i];
		double inputstartx = ccalipergraphic->m_pdStart.x;
		double inputstarty = ccalipergraphic->m_pdStart.y;
		double outputstartx = matrixtransform00 * inputstartx + matrixtransform01 * inputstarty + translationX;
		double outputstarty = matrixtransform10 * inputstartx + matrixtransform11 * inputstarty + translationY;
		double inputcenterx = ccalipergraphic->m_nCaliperCenterx;
		double inputcentery = ccalipergraphic->m_nCaliperCentery;
		double outputcenterx = matrixtransform00 * inputcenterx + matrixtransform01 * inputcentery + translationX;
		double outputcentery = matrixtransform10 * inputcenterx + matrixtransform11 * inputcentery + translationY;
		AllEdges.at<double>(i, 3) = GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(AllEdges.at<double>(i, 0), AllEdges.at<double>(i, 1)))-
			GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(outputcenterx, outputcentery));
	}
	//[3]计分函数相关
	int numResults;
	if (ccalipergraphic->m_nIfEdgePair == 0) {
		numResults = ccalipergraphic->EdgePointsAll.size();
	}
	else {
		numResults = ccalipergraphic->EdgePairs.size();
	}
	//
	auto& AllScoresInfo = *outResult.AllScoresInfo;
	if (ccalipergraphic->EachScoresAll.size() > 0) {
		AllScoresInfo = cv::Mat(numResults, ccalipergraphic->EachScoresAll[0].size() + 2, CV_64FC1);
		for (int i = 0; i < numResults; i++) {
			//
			AllScoresInfo.at<double>(i, 0) = ccalipergraphic->IfEdgeSelected[i];
			AllScoresInfo.at<double>(i, 1) = ccalipergraphic->ScoresAll[i];
			//
			for (int j = 2; j < AllScoresInfo.cols; j++) {
				AllScoresInfo.at<double>(i, j) = ccalipergraphic->EachScoresAll[i][j - 2];
			}
		}
	}
	else {
		AllScoresInfo = cv::Mat(0, 0, CV_64FC1);
	}
	//[4]边缘对特有信息
	if (ccalipergraphic->m_nIfEdgePair == 1) {
		auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
		AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
		//
		for (int i = 0; i < numResults; i++) {
			//
			//AllPairEdgeInfos.at<double>(i, 0) = ccalipergraphic->EdgePairs[i].distance;
			cv::Point2d point0_(AllEdges.at<double>(ccalipergraphic->EdgePairs[i].indexEdge0, 0), AllEdges.at<double>(ccalipergraphic->EdgePairs[i].indexEdge0, 1));
			cv::Point2d point1_(AllEdges.at<double>(ccalipergraphic->EdgePairs[i].indexEdge1, 0), AllEdges.at<double>(ccalipergraphic->EdgePairs[i].indexEdge1, 1));
			AllPairEdgeInfos.at<double>(i, 0) = GetPPDistance(point0_, point1_); 
			//
			AllPairEdgeInfos.at<double>(i, 1) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge0;
			AllPairEdgeInfos.at<double>(i, 2) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge1;
			//
			double inputPointx = ccalipergraphic->EdgePairs[i].center.x;
			double inputPointy = ccalipergraphic->EdgePairs[i].center.y;
			//
			AllPairEdgeInfos.at<double>(i, 3) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
			AllPairEdgeInfos.at<double>(i, 4) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
		}
	}
	//[5]其他
	outResult.Distances = -1;
	outResult.Flag = -1;
	//
	return;
}



//[c++接口]
DLL_API bool ccSetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ccParamNamesCaliper_Ins inParams, cv::Vec6d& inRegions)
{
	bool flag = ccalipergraphic->set_parameters_cc(inParams, inRegions[0], inRegions[1], inRegions[2], inRegions[3], inRegions[4]);
	return flag;
}


DLL_API void ccRunCaliperInsTool(CCalipers_Ins * ccalipergraphic, cv::Mat& inImage, ccInsCaliperResultcc& outResultPtr)
{
	ccInsCaliperResultcc& outResult = outResultPtr;

	cv::Mat ImageInput = inImage;
	ccalipergraphic->run(ImageInput);

	//【结果传出】
	//[1]投影信息
	auto& ProjectionValues = outResult.ProjectionValues;
	ProjectionValues = cv::Mat(2, ccalipergraphic->ProjectionFilteredValues.size(), CV_64FC1);
	for (int i = 0; i < ProjectionValues.cols; i++) {
		ProjectionValues.at<double>(0, i) = ccalipergraphic->ProjectionFilteredValues[i];
		ProjectionValues.at<double>(1, i) = ccalipergraphic->GradientValues[i];
	}
	//[2]全部取点位置信息
	auto& AllEdges = outResult.AllEdges;
	AllEdges = cv::Mat(ccalipergraphic->EdgePointsAll.size(), 6, CV_64FC1);
	for (int i = 0; i < AllEdges.rows; i++) {
		AllEdges.at<double>(i, 0) = ccalipergraphic->EdgePointsAll[i].x;
		AllEdges.at<double>(i, 1) = ccalipergraphic->EdgePointsAll[i].y;
		AllEdges.at<double>(i, 2) = ccalipergraphic->ContrastsAll[i];
		AllEdges.at<double>(i, 3) = ccalipergraphic->PositionsAll[i];
		AllEdges.at<double>(i, 4) = ccalipergraphic->PositionXsAll[i];
		AllEdges.at<double>(i, 5) = ccalipergraphic->PositionYsAll[i];
	}
	//[3]计分函数相关
	int numResults;
	if (ccalipergraphic->m_nIfEdgePair == 0) {
		numResults = ccalipergraphic->EdgePointsAll.size();
	}
	else {
		numResults = ccalipergraphic->EdgePairs.size();
	}
	//
	auto& AllScoresInfo = outResult.AllScoresInfo;
	if (ccalipergraphic->EachScoresAll.size()>0) {
		AllScoresInfo = cv::Mat(numResults, ccalipergraphic->EachScoresAll[0].size() + 2, CV_64FC1);
		for (int i = 0; i < numResults; i++) {
			//
			AllScoresInfo.at<double>(i, 0) = ccalipergraphic->IfEdgeSelected[i];
			AllScoresInfo.at<double>(i, 1) = ccalipergraphic->ScoresAll[i];
			//
			for (int j = 2; j < AllScoresInfo.cols; j++) {
				AllScoresInfo.at<double>(i, j) = ccalipergraphic->EachScoresAll[i][j - 2];
			}
		}
	}
	else {
		AllScoresInfo = cv::Mat(0, 0, CV_64FC1);
	}
	//[4]边缘对特有信息
	if (ccalipergraphic->m_nIfEdgePair == 1) {
		auto& AllPairEdgeInfos = outResult.AllPairEdgeInfos;
		AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
		//
		for (int i = 0; i < numResults; i++) {
			//
			AllPairEdgeInfos.at<double>(i, 0) = ccalipergraphic->EdgePairs[i].distance;
			//
			AllPairEdgeInfos.at<double>(i, 1) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge0;
			AllPairEdgeInfos.at<double>(i, 2) = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge1;
			AllPairEdgeInfos.at<double>(i, 3) = ccalipergraphic->EdgePairs[i].center.x;
			AllPairEdgeInfos.at<double>(i, 4) = ccalipergraphic->EdgePairs[i].center.y;
		}
	}
	//
	outResult.Distances = -1;
	outResult.Flag = -1;
	return;
}








//【2】findline

DLL_API RUNTYPE CreateFindLineInsInstance(MetrologyLineIns *& findlinetoolIns) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	findlinetoolIns = new MetrologyLineIns();
	//
	return res;
}


DLL_API void DestroyFindLineInsInstance(MetrologyLineIns * findlinetoolIns) {
	if (findlinetoolIns != NULL)
		delete findlinetoolIns;
}

//[c#接口]
DLL_API bool SetFindLineInsParameters(MetrologyLineIns * findlinetool, ParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> *inRegions)
{
	//Cv::Vec6d元素定义：CenterX，CenterY，Degrees，Width_SearchLengths，Height_Projections,
	auto& region = (*inRegions);
	//
	vector<double> CenterXs;
	vector<double> CenterYs;
	vector<double> Degrees;
	vector<double> Width_SearchLengths;
	vector<double> Height_Projections;
	for (int i = 0; i < region.size(); i++) {
		CenterXs.push_back(region[i][0]);
		CenterYs.push_back(region[i][1]);
		Degrees.push_back(region[i][2]);
		Width_SearchLengths.push_back(region[i][3]);
		Height_Projections.push_back(region[i][4]);
	}
	bool flag = findlinetool->set_parameters(inParams, CenterXs, CenterYs, Degrees, Width_SearchLengths, Height_Projections);
	return flag;
}


DLL_API bool RunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat* inImage, ccInsFindLineResult* outResultPtr) {
	ccInsFindLineResult& outResult = *outResultPtr;

	cv::Mat& ImageInput = *inImage;


	bool flag = findlinetool->run(ImageInput);

	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundLines = *outResult.VecPtrToFoundLines;
	VecPtrToFoundLines.resize(findlinetool->lineResult.size());

	auto& VecPtrToFoundSegments = *outResult.VecPtrToFoundSegments;
	VecPtrToFoundSegments.resize(findlinetool->lineResult.size());

	
	for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
		VecPtrToFoundLines[i] = { findlinetool->lineResult[i].start.x,  findlinetool->lineResult[i].start.y, findlinetool->lineResult[i].angle,0 };
		VecPtrToFoundSegments[i] = { findlinetool->linesegmentResult[i].start.x, findlinetool->linesegmentResult[i].start.y
			                        ,  findlinetool->linesegmentResult[i].end.x,  findlinetool->linesegmentResult[i].end.y };
    }
	//[2.卡尺个数传出]
	outResult.NumCalipers = findlinetool->CaliperResults.size();
	outResult.RMS = findlinetool->RMS;
	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;
	//
	for (int i = 0; i < outResult.NumCalipers; ++i) {
		auto& outResult = *arrPtrToCaliperResults;
	    //【结果传出】
	    //[1]投影信息
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues = cv::Mat(2, findlinetool->ProjectionFilteredValues[i].size(), CV_64FC1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValues.at<double>(0, j) = findlinetool->ProjectionFilteredValues[i][j];
			ProjectionValues.at<double>(1, j) = findlinetool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findlinetool->EdgePointsAll[i].size(), 6, CV_64FC1);
		for (int j = 0; j < AllEdges.rows; j++) {
			AllEdges.at<double>(j, 0) = findlinetool->EdgePointsAll[i][j].x;
			AllEdges.at<double>(j, 1) = findlinetool->EdgePointsAll[i][j].y;
			AllEdges.at<double>(j, 2) = findlinetool->ContrastsAll[i][j];
			AllEdges.at<double>(j, 3) = findlinetool->PositionsAll[i][j];
			AllEdges.at<double>(j, 4) = findlinetool->PositionXsAll[i][j];
			AllEdges.at<double>(j, 5) = findlinetool->PositionYsAll[i][j];
		}
		//[3]计分函数相关
		int numResults;
		if (findlinetool->m_nIfEdgePair == 0) {
			numResults = findlinetool->EdgePointsAll[i].size();
		}
		else {
			numResults = findlinetool->EdgePairsAll[i].size();
		}
		//
		auto& AllScoresInfo = *outResult.AllScoresInfo;
		if (findlinetool->EachScoresAll[i].size()>0) {
			AllScoresInfo = cv::Mat(numResults, findlinetool->EachScoresAll[i][0].size() + 2, CV_64FC1);
			for (int j = 0; j < numResults; j++) {
				//
				AllScoresInfo.at<double>(j, 0) = findlinetool->IfEdgeSelected[i][j];
				AllScoresInfo.at<double>(j, 1) = findlinetool->ScoresAll[i][j];
				//
				for (int k = 2; k < AllScoresInfo.cols; k++) {
					AllScoresInfo.at<double>(j, k) = findlinetool->EachScoresAll[i][j][k - 2];
				}
			}
		}
		else {
			AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

		}
		//[4]边缘对特有信息
		if (findlinetool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				//
				AllPairEdgeInfos.at<double>(j, 0) = findlinetool->EdgePairsAll[i][j].distance;
				//
				AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge1;
				AllPairEdgeInfos.at<double>(j, 3) = findlinetool->EdgePairsAll[i][j].center.x;
				AllPairEdgeInfos.at<double>(j, 4) = findlinetool->EdgePairsAll[i][j].center.y;
			}
		}
		//
		outResult.Distances = findlinetool->Distances[i];
		outResult.Flag = findlinetool->IfOnLineresult[i];
		arrPtrToCaliperResults++;
	}
	//
	return flag;
}


DLL_API bool RunFindLineTool_mappingc(MetrologyLineIns * findlinetool, cv::Mat* inImage, ccInsFindLineResult* outResultPtr,
	double matrixtransform00, double matrixtransform01, double matrixtransform10, double matrixtransform11, 
	double translationX, double translationY) {


	//double  matrixtransform00 = 1.0;
	//double  matrixtransform01 = 0.0;
	//double  matrixtransform10 = 0.0; 
	//double matrixtransform11 = 1.0;
	//double translationX = 0.0;
	//double translationY = 0.0;
	//InsTransform2DLinear instransform2D;
	//instransform2D.SetScalingsRotationsTranslation( scalingX_,  scalingY_,  rotationX_,  rotationY_,  translationX_,  translationY_);
	//instransform2D.GetMatrixElementsTranslation(matrixtransform00, matrixtransform01, matrixtransform10, matrixtransform11,
	//	translationX, translationY);



	ccInsFindLineResult& outResult = *outResultPtr;
	cv::Mat& ImageInput = *inImage;
	bool flag = findlinetool->run(ImageInput);
	//

	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundLines = *outResult.VecPtrToFoundLines;
	VecPtrToFoundLines.resize(findlinetool->lineResult.size());

	auto& VecPtrToFoundSegments = *outResult.VecPtrToFoundSegments;
	VecPtrToFoundSegments.resize(findlinetool->lineResult.size());


	for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
		double linex = findlinetool->lineResult[i].start.x;
		double liney = findlinetool->lineResult[i].start.y;
		//
		VecPtrToFoundLines[i] = { matrixtransform00 * linex + matrixtransform01 * liney + translationX,
			 matrixtransform10 * linex + matrixtransform11 * liney + translationY,
			MapAngle(findlinetool->lineResult[i].angle,  matrixtransform00,   matrixtransform01,   matrixtransform10,  matrixtransform11, translationX,  translationY),
			0 };
		//
		double linesegmentx0 = findlinetool->linesegmentResult[i].start.x;
		double linesegmenty0 = findlinetool->linesegmentResult[i].start.y;
		double linesegmentx1 = findlinetool->linesegmentResult[i].end.x;
		double linesegmenty1 = findlinetool->linesegmentResult[i].end.y;
		VecPtrToFoundSegments[i] = { matrixtransform00 * linesegmentx0 + matrixtransform01 * linesegmenty0 + translationX,
			 matrixtransform10 * linesegmentx0 + matrixtransform11 * linesegmenty0 + translationY,
			 matrixtransform00 * linesegmentx1 + matrixtransform01 * linesegmenty1 + translationX,
			 matrixtransform10 * linesegmentx1 + matrixtransform11 * linesegmenty1 + translationY };
	}
	//[2.卡尺个数传出]
	outResult.NumCalipers = findlinetool->CaliperResults.size();
	outResult.RMS = findlinetool->RMS;
	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;
	//
	for (int i = 0; i < outResult.NumCalipers; ++i) {
		auto& outResult = *arrPtrToCaliperResults;
		//【结果传出】
		//[1]投影信息
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues = cv::Mat(2, findlinetool->ProjectionFilteredValues[i].size(), CV_64FC1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValues.at<double>(0, j) = findlinetool->ProjectionFilteredValues[i][j];
			ProjectionValues.at<double>(1, j) = findlinetool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findlinetool->EdgePointsAll[i].size(), 6, CV_64FC1);
		//映射卡尺起点和中点，以便计算position
		double inputstartx = findlinetool->startPointsAll[i].x;
		double inputstarty = findlinetool->startPointsAll[i].y;
		double outputstartx = matrixtransform00 * inputstartx + matrixtransform01 * inputstarty + translationX;
		double outputstarty = matrixtransform10 * inputstartx + matrixtransform11 * inputstarty + translationY;
		//
		double inputcenterx = findlinetool->centerPointsAll[i].x;
		double inputcentery = findlinetool->centerPointsAll[i].y;
		double outputcenterx = matrixtransform00 * inputcenterx + matrixtransform01 * inputcentery + translationX;
		double outputcentery = matrixtransform10 * inputcenterx + matrixtransform11 * inputcentery + translationY;
		//
		for (int j = 0; j < AllEdges.rows; j++) {
			double inputPointx = findlinetool->EdgePointsAll[i][j].x;
			double inputPointy = findlinetool->EdgePointsAll[i][j].y;
			//
			AllEdges.at<double>(j, 0) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
			AllEdges.at<double>(j, 1) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
			AllEdges.at<double>(j, 2) = findlinetool->ContrastsAll[i][j];
			AllEdges.at<double>(j, 4) = findlinetool->PositionXsAll[i][j];
			AllEdges.at<double>(j, 5) = findlinetool->PositionYsAll[i][j];
			//
			// AllEdges.at<double>(j, 3) = findlinetool->PositionsAll[i][j];
			AllEdges.at<double>(j, 3) = GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(AllEdges.at<double>(j, 0), AllEdges.at<double>(j, 1)))-
				GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(outputcenterx, outputcentery));

		}
		//[3]计分函数相关
		int numResults;
		if (findlinetool->m_nIfEdgePair == 0) {
			numResults = findlinetool->EdgePointsAll[i].size();
		}
		else {
			numResults = findlinetool->EdgePairsAll[i].size();
		}
		//
		auto& AllScoresInfo = *outResult.AllScoresInfo;
		if (findlinetool->EachScoresAll[i].size() > 0) {
			AllScoresInfo = cv::Mat(numResults, findlinetool->EachScoresAll[i][0].size() + 2, CV_64FC1);
			for (int j = 0; j < numResults; j++) {
				//
				AllScoresInfo.at<double>(j, 0) = findlinetool->IfEdgeSelected[i][j];
				AllScoresInfo.at<double>(j, 1) = findlinetool->ScoresAll[i][j];
				//
				for (int k = 2; k < AllScoresInfo.cols; k++) {
					AllScoresInfo.at<double>(j, k) = findlinetool->EachScoresAll[i][j][k - 2];
				}
			}
		}
		else {
			AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

		}
		//[4]边缘对特有信息
		if (findlinetool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				//
				cv::Point2d point0_(AllEdges.at<double>(findlinetool->EdgePairsAll[i][j].indexEdge0, 0), AllEdges.at<double>(findlinetool->EdgePairsAll[i][j].indexEdge0, 1));
				cv::Point2d point1_(AllEdges.at<double>(findlinetool->EdgePairsAll[i][j].indexEdge1, 0), AllEdges.at<double>(findlinetool->EdgePairsAll[i][j].indexEdge1, 1));
				AllPairEdgeInfos.at<double>(j, 0) = GetPPDistance(point0_, point1_);
				//
				AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge1;
				//
				double inputPointx =  findlinetool->EdgePairsAll[i][j].center.x;
				double inputPointy = findlinetool->EdgePairsAll[i][j].center.y;
				AllPairEdgeInfos.at<double>(j, 3) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
				AllPairEdgeInfos.at<double>(j, 4) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
			}
		}
		//计算distance
		if (findlinetool->m_nIfEdgePair == 0) {
			if (findlinetool->Distances[i]<0) {
				outResult.Distances = findlinetool->Distances[i];
			}
			else {
				auto& AllEdges = *outResult.AllEdges;
				for (int z = 0; z < findlinetool->IfEdgeSelected[i].size(); z++) {
					if (findlinetool->IfEdgeSelected[i][z] > 0.5) {
						outResult.Distances = GetPLDistance(AllEdges.at<double>(z, 0),
							AllEdges.at<double>(z, 1),
							InsLine(VecPtrToFoundLines[0][0], VecPtrToFoundLines[0][1], VecPtrToFoundLines[0][2]));
						break;
					}
				}
			}
		}
		else {
			if (findlinetool->Distances[i] < 0) {
				outResult.Distances = findlinetool->Distances[i];
			}
			else {
				auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
				for (int z = 0; z < findlinetool->IfEdgeSelected[i].size(); z++) {
					if (findlinetool->IfEdgeSelected[i][z] > 0.5) {
						outResult.Distances = GetPLDistance( AllPairEdgeInfos.at<double>(z, 3),
							AllPairEdgeInfos.at<double>(z, 4),
							InsLine(VecPtrToFoundLines[0][0], VecPtrToFoundLines[0][1], VecPtrToFoundLines[0][2]));
						break;
					}
				}
			}
		}
		////outResult.Distances = findlinetool->Distances[i];
		outResult.Flag = findlinetool->IfOnLineresult[i];
		arrPtrToCaliperResults++;
	}
	//
	return flag;
}

//[c++接口]
DLL_API bool ccSetFindLineInsParameters(MetrologyLineIns * findlinetool, ccParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> &inRegions)
{
	//Cv::Vec6d元素定义：CenterX，CenterY，Degrees，Width_SearchLengths，Height_Projections,
	auto& region = inRegions;
	//
	vector<double> CenterXs;
	vector<double> CenterYs;
	vector<double> Degrees;
	vector<double> Width_SearchLengths;
	vector<double> Height_Projections;
	for (int i = 0; i < region.size(); i++) {
		CenterXs.push_back(region[i][0]);
		CenterYs.push_back(region[i][1]);
		Degrees.push_back(region[i][2]);
		Width_SearchLengths.push_back(region[i][3]);
		Height_Projections.push_back(region[i][4]);
	}
	bool flag = findlinetool->set_parameters(inParams, CenterXs, CenterYs, Degrees, Width_SearchLengths, Height_Projections);
	return flag;
}


DLL_API bool ccRunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat& inImage, ccInsFindLineResultcc& outResultPtr) {
	ccInsFindLineResultcc& outResult = outResultPtr;

	cv::Mat ImageInput = inImage;


	bool flag = findlinetool->run(ImageInput);

	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundLines = outResult.VecPtrToFoundLines;
	VecPtrToFoundLines.resize(findlinetool->lineResult.size());

	auto& VecPtrToFoundSegments = outResult.VecPtrToFoundSegments;
	VecPtrToFoundSegments.resize(findlinetool->lineResult.size());


	for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
		VecPtrToFoundLines[i] = { findlinetool->lineResult[i].start.x,  findlinetool->lineResult[i].start.y, findlinetool->lineResult[i].angle,0 };
		VecPtrToFoundSegments[i] = { findlinetool->linesegmentResult[i].start.x, findlinetool->linesegmentResult[i].start.y
									,  findlinetool->linesegmentResult[i].end.x,  findlinetool->linesegmentResult[i].end.y };

	}



	//[2.卡尺个数传出]
	int NumCalipers = findlinetool->CaliperResults.size();
	outResult.RMS = findlinetool->RMS;
	//[3.解析卡尺结果]
	outResult.ArrPtrToCaliperResults.resize(findlinetool->CaliperResults.size());
	//
	for (int i = 0; i < outResult.ArrPtrToCaliperResults.size(); ++i) {
		auto& outResultcaliper = outResult.ArrPtrToCaliperResults[i];
		//【结果传出】
		//[1]投影信息
		auto& ProjectionValues = outResultcaliper.ProjectionValues;
		ProjectionValues = cv::Mat(2, findlinetool->ProjectionFilteredValues[i].size(), CV_64FC1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValues.at<double>(0, j) = findlinetool->ProjectionFilteredValues[i][j];
			ProjectionValues.at<double>(1, j) = findlinetool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = outResultcaliper.AllEdges;
		AllEdges = cv::Mat(findlinetool->EdgePointsAll[i].size(), 6, CV_64FC1);
		for (int j = 0; j < AllEdges.rows; j++) {
			AllEdges.at<double>(j, 0) = findlinetool->EdgePointsAll[i][j].x;
			AllEdges.at<double>(j, 1) = findlinetool->EdgePointsAll[i][j].y;
			AllEdges.at<double>(j, 2) = findlinetool->ContrastsAll[i][j];
			AllEdges.at<double>(j, 3) = findlinetool->PositionsAll[i][j];
			AllEdges.at<double>(j, 4) = findlinetool->PositionXsAll[i][j];
			AllEdges.at<double>(j, 5) = findlinetool->PositionYsAll[i][j];
		}
		//[3]计分函数相关
		int numResults;
		if (findlinetool->m_nIfEdgePair == 0) {
			numResults = findlinetool->EdgePointsAll[i].size();
		}
		else {
			numResults = findlinetool->EdgePairsAll[i].size();
		}
		//
		auto& AllScoresInfo = outResultcaliper.AllScoresInfo;
		if (findlinetool->EachScoresAll[i].size() > 0) {
			AllScoresInfo = cv::Mat(numResults, findlinetool->EachScoresAll[i][0].size() + 2, CV_64FC1);
			for (int j = 0; j < numResults; j++) {
				//
				AllScoresInfo.at<double>(j, 0) = findlinetool->IfEdgeSelected[i][j];
				AllScoresInfo.at<double>(j, 1) = findlinetool->ScoresAll[i][j];
				//
				for (int k = 2; k < AllScoresInfo.cols; k++) {
					AllScoresInfo.at<double>(j, k) = findlinetool->EachScoresAll[i][j][k - 2];
				}
			}
		}
		else {
			AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

		}
		
		//[4]边缘对特有信息
		if (findlinetool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = outResultcaliper.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				//
				AllPairEdgeInfos.at<double>(j, 0) = findlinetool->EdgePairsAll[i][j].distance;
				//
				AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge1;
				AllPairEdgeInfos.at<double>(j, 3) = findlinetool->EdgePairsAll[i][j].center.x;
				AllPairEdgeInfos.at<double>(j, 4) = findlinetool->EdgePairsAll[i][j].center.y;
			}
		}
		//
		outResultcaliper.Distances = findlinetool->Distances[i];
		outResultcaliper.Flag = findlinetool->IfOnLineresult[i];
	}

	//
	return flag;
}


DLL_API bool GetFindLineInsCalipers(ParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> &CaliperRegions, int Outward) {
	//
	double insFindLineRegionDataStartX = inParams.Startx_line_Ins;
	double insFindLineRegionDataStartY = inParams.Starty_line_Ins;
	double insFindLineRegionDataEndX = inParams.Endx_line_Ins;
	double insFindLineRegionDataEndY = inParams.Endy_line_Ins;
	//
	CaliperRegions.resize(inParams.CalipersNum_line_Ins);
	for (int i = 0; i < inParams.CalipersNum_line_Ins; i++) {
		cv::Vec6d calipernow;
		//
		double num = insFindLineRegionDataEndX - insFindLineRegionDataStartX;
		double num2 = insFindLineRegionDataEndY - insFindLineRegionDataStartY;
		double num3 = sqrt(num * num + num2 * num2) / (double)inParams.CalipersNum_line_Ins;
		double num4 = atan2(num2, num);
		double num5 = cos(num4);
		double num6 = sin(num4);
		for (int i = 0; i < inParams.CalipersNum_line_Ins; i++)
		{
			double num7 = ((double)i + 0.5) * num3;
			double centerX = insFindLineRegionDataStartX + num7 * num5;
			double centerY = insFindLineRegionDataStartY + num7 * num6;
			double num8 = num4 + PI / 2.0;
			if (Outward)
			{
				num8 += PI;
			}
			//
			CaliperRegions[i][0] = centerX;
			CaliperRegions[i][1] = centerY;
			CaliperRegions[i][2] = normalizeAngle(num8);
			CaliperRegions[i][3] = inParams.Width_SearchLength_caliper_Ins;
			CaliperRegions[i][4] = inParams.Height_Projection_caliper_Ins;
		}
	}
	return true;
}



//【3】findcorner

DLL_API RUNTYPE CreateFindCornerInsInstance(MetrologyCornerIns *& findcornertoolIns) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	findcornertoolIns = new MetrologyCornerIns();
	//
	return res;
}


DLL_API void DestroyFindCornerInsInstance(MetrologyCornerIns * findcornertoolIns) {
	if (findcornertoolIns != NULL)
		delete findcornertoolIns;
}


DLL_API int RunFindCornerTool(MetrologyCornerIns * findcornertoolIns, cv::Mat* inImage, ccInsFindCornerResult* outResultPtr) {
	//
	cv::Mat& ImageInput = *inImage;
	bool flag = findcornertoolIns->run(ImageInput);
	if (flag ==0 ) {
		ccInsFindCornerResult& outResultCorner = *outResultPtr;
		outResultCorner.IfLine0 = 0;
		outResultCorner.IfLine1 = 0;
		outResultCorner.IfCorner = 0;
		return 0;
	}

	//【结果传出】
	ccInsFindCornerResult& outResultCorner = *outResultPtr;
	//【line0】
	if (findcornertoolIns->IfLine0) {
		//
		outResultCorner.IfLine0 = 1;
		//
		ccInsFindLineResult& outResultLine0 = outResultCorner.lineresult0;
		// 【结果传出】
	    // [1.直线、线段结果传出]
		auto& VecPtrToFoundLines = *outResultLine0.VecPtrToFoundLines;
		VecPtrToFoundLines.resize(findcornertoolIns->findlinetool0.lineResult.size());

		auto& VecPtrToFoundSegments = *outResultLine0.VecPtrToFoundSegments;
		VecPtrToFoundSegments.resize(findcornertoolIns->findlinetool0.lineResult.size());


		for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
			VecPtrToFoundLines[i] = { findcornertoolIns->findlinetool0.lineResult[i].start.x,  findcornertoolIns->findlinetool0.lineResult[i].start.y,findcornertoolIns->findlinetool0.lineResult[i].angle,0 };
			VecPtrToFoundSegments[i] = { findcornertoolIns->findlinetool0.linesegmentResult[i].start.x, findcornertoolIns->findlinetool0.linesegmentResult[i].start.y
										,  findcornertoolIns->findlinetool0.linesegmentResult[i].end.x,  findcornertoolIns->findlinetool0.linesegmentResult[i].end.y };

		}
		//[2.卡尺个数传出]
		outResultLine0.NumCalipers = findcornertoolIns->findlinetool0.CaliperResults.size();
		outResultLine0.RMS = findcornertoolIns->findlinetool0.RMS;
		//[3.解析卡尺结果]
		ccInsCaliperResult* arrPtrToCaliperResults = outResultLine0.ArrPtrToCaliperResults;
		//
		for (int i = 0; i < outResultLine0.NumCalipers; ++i) {
			auto& outResult = *arrPtrToCaliperResults;
			//【结果传出】
			//[1]投影信息
			auto& ProjectionValues = *outResult.ProjectionValues;
			ProjectionValues = cv::Mat(2, findcornertoolIns->findlinetool0.ProjectionFilteredValues[i].size(), CV_64FC1);
			for (int j = 0; j < ProjectionValues.cols; j++) {
				ProjectionValues.at<double>(0, j) = findcornertoolIns->findlinetool0.ProjectionFilteredValues[i][j];
				ProjectionValues.at<double>(1, j) = findcornertoolIns->findlinetool0.GradientValues[i][j];
			}
			//[2]全部取点位置信息
			auto& AllEdges = *outResult.AllEdges;
			AllEdges = cv::Mat(findcornertoolIns->findlinetool0.EdgePointsAll[i].size(), 6, CV_64FC1);
			for (int j = 0; j < AllEdges.rows; j++) {
				AllEdges.at<double>(j, 0) = findcornertoolIns->findlinetool0.EdgePointsAll[i][j].x;
				AllEdges.at<double>(j, 1) = findcornertoolIns->findlinetool0.EdgePointsAll[i][j].y;
				AllEdges.at<double>(j, 2) = findcornertoolIns->findlinetool0.ContrastsAll[i][j];
				AllEdges.at<double>(j, 3) = findcornertoolIns->findlinetool0.PositionsAll[i][j];
				AllEdges.at<double>(j, 4) = findcornertoolIns->findlinetool0.PositionXsAll[i][j];
				AllEdges.at<double>(j, 5) = findcornertoolIns->findlinetool0.PositionYsAll[i][j];
			}
			//[3]计分函数相关
			int numResults;
			if (findcornertoolIns->findlinetool0.m_nIfEdgePair == 0) {
				numResults = findcornertoolIns->findlinetool0.EdgePointsAll[i].size();
			}
			else {
				numResults = findcornertoolIns->findlinetool0.EdgePairsAll[i].size();
			}
			//
			auto& AllScoresInfo = *outResult.AllScoresInfo;
			if (findcornertoolIns->findlinetool0.EachScoresAll[i].size() > 0) {
				AllScoresInfo = cv::Mat(numResults, findcornertoolIns->findlinetool0.EachScoresAll[i][0].size() + 2, CV_64FC1);
				for (int j = 0; j < numResults; j++) {
					//
					AllScoresInfo.at<double>(j, 0) = findcornertoolIns->findlinetool0.IfEdgeSelected[i][j];
					AllScoresInfo.at<double>(j, 1) = findcornertoolIns->findlinetool0.ScoresAll[i][j];
					//
					for (int k = 2; k < AllScoresInfo.cols; k++) {
						AllScoresInfo.at<double>(j, k) = findcornertoolIns->findlinetool0.EachScoresAll[i][j][k - 2];
					}
				}
			}
			else {
				AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

			}
			//[4]边缘对特有信息
			if (findcornertoolIns->findlinetool0.m_nIfEdgePair == 1) {
				auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
				AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
				//
				for (int j = 0; j < numResults; j++) {
					//
					AllPairEdgeInfos.at<double>(j, 0) = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].distance;
					//
					AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findcornertoolIns->findlinetool0.EdgePairsAll[i][j].indexEdge0;
					AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findcornertoolIns->findlinetool0.EdgePairsAll[i][j].indexEdge1;
					AllPairEdgeInfos.at<double>(j, 3) = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].center.x;
					AllPairEdgeInfos.at<double>(j, 4) = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].center.y;
				}
			}
			//
			outResult.Distances = findcornertoolIns->findlinetool0.Distances[i];
			outResult.Flag = findcornertoolIns->findlinetool0.IfOnLineresult[i];
			arrPtrToCaliperResults++;
		}
	}
	else {
		//
		outResultCorner.IfLine0 = 0;
	}
	//【line1】
	if (findcornertoolIns->IfLine1) {
		//
		outResultCorner.IfLine1 = 1;
		//
		ccInsFindLineResult& outResultLine1 = outResultCorner.lineresult1;
		// 【结果传出】
		// [1.直线、线段结果传出]
		auto& VecPtrToFoundLines = *outResultLine1.VecPtrToFoundLines;
		VecPtrToFoundLines.resize(findcornertoolIns->findlinetool1.lineResult.size());

		auto& VecPtrToFoundSegments = *outResultLine1.VecPtrToFoundSegments;
		VecPtrToFoundSegments.resize(findcornertoolIns->findlinetool1.lineResult.size());


		for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
			VecPtrToFoundLines[i] = { findcornertoolIns->findlinetool1.lineResult[i].start.x,  findcornertoolIns->findlinetool1.lineResult[i].start.y,findcornertoolIns->findlinetool1.lineResult[i].angle,0 };
			VecPtrToFoundSegments[i] = { findcornertoolIns->findlinetool1.linesegmentResult[i].start.x, findcornertoolIns->findlinetool1.linesegmentResult[i].start.y
										,  findcornertoolIns->findlinetool1.linesegmentResult[i].end.x,  findcornertoolIns->findlinetool1.linesegmentResult[i].end.y };

		}
		//[2.卡尺个数传出]
		outResultLine1.NumCalipers = findcornertoolIns->findlinetool1.CaliperResults.size();
		outResultLine1.RMS = findcornertoolIns->findlinetool1.RMS;
		//[3.解析卡尺结果]
		ccInsCaliperResult* arrPtrToCaliperResults = outResultLine1.ArrPtrToCaliperResults;
		//
		for (int i = 0; i < outResultLine1.NumCalipers; ++i) {
			auto& outResult = *arrPtrToCaliperResults;
			//【结果传出】
			//[1]投影信息
			auto& ProjectionValues = *outResult.ProjectionValues;
			ProjectionValues = cv::Mat(2, findcornertoolIns->findlinetool1.ProjectionFilteredValues[i].size(), CV_64FC1);
			for (int j = 0; j < ProjectionValues.cols; j++) {
				ProjectionValues.at<double>(0, j) = findcornertoolIns->findlinetool1.ProjectionFilteredValues[i][j];
				ProjectionValues.at<double>(1, j) = findcornertoolIns->findlinetool1.GradientValues[i][j];
			}
			//[2]全部取点位置信息
			auto& AllEdges = *outResult.AllEdges;
			AllEdges = cv::Mat(findcornertoolIns->findlinetool1.EdgePointsAll[i].size(), 6, CV_64FC1);
			for (int j = 0; j < AllEdges.rows; j++) {
				AllEdges.at<double>(j, 0) = findcornertoolIns->findlinetool1.EdgePointsAll[i][j].x;
				AllEdges.at<double>(j, 1) = findcornertoolIns->findlinetool1.EdgePointsAll[i][j].y;
				AllEdges.at<double>(j, 2) = findcornertoolIns->findlinetool1.ContrastsAll[i][j];
				AllEdges.at<double>(j, 3) = findcornertoolIns->findlinetool1.PositionsAll[i][j];
				AllEdges.at<double>(j, 4) = findcornertoolIns->findlinetool1.PositionXsAll[i][j];
				AllEdges.at<double>(j, 5) = findcornertoolIns->findlinetool1.PositionYsAll[i][j];
			}
			//[3]计分函数相关
			int numResults;
			if (findcornertoolIns->findlinetool1.m_nIfEdgePair == 0) {
				numResults = findcornertoolIns->findlinetool1.EdgePointsAll[i].size();
			}
			else {
				numResults = findcornertoolIns->findlinetool1.EdgePairsAll[i].size();
			}
			//
			auto& AllScoresInfo = *outResult.AllScoresInfo;
			if (findcornertoolIns->findlinetool1.EachScoresAll[i].size() > 0) {
				AllScoresInfo = cv::Mat(numResults, findcornertoolIns->findlinetool1.EachScoresAll[i][0].size() + 2, CV_64FC1);
				for (int j = 0; j < numResults; j++) {
					//
					AllScoresInfo.at<double>(j, 0) = findcornertoolIns->findlinetool1.IfEdgeSelected[i][j];
					AllScoresInfo.at<double>(j, 1) = findcornertoolIns->findlinetool1.ScoresAll[i][j];
					//
					for (int k = 2; k < AllScoresInfo.cols; k++) {
						AllScoresInfo.at<double>(j, k) = findcornertoolIns->findlinetool1.EachScoresAll[i][j][k - 2];
					}
				}
			}
			else {
				AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

			}
			//[4]边缘对特有信息
			if (findcornertoolIns->findlinetool1.m_nIfEdgePair == 1) {
				auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
				AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
				//
				for (int j = 0; j < numResults; j++) {
					//
					AllPairEdgeInfos.at<double>(j, 0) = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].distance;
					//
					AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findcornertoolIns->findlinetool1.EdgePairsAll[i][j].indexEdge0;
					AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findcornertoolIns->findlinetool1.EdgePairsAll[i][j].indexEdge1;
					AllPairEdgeInfos.at<double>(j, 3) = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].center.x;
					AllPairEdgeInfos.at<double>(j, 4) = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].center.y;
				}
			}
			//
			outResult.Distances = findcornertoolIns->findlinetool1.Distances[i];
			outResult.Flag = findcornertoolIns->findlinetool1.IfOnLineresult[i];
			arrPtrToCaliperResults++;
		}
	}
	else {
		//
		outResultCorner.IfLine1 = 0;
	}
	//【Corner】
	if (findcornertoolIns->IfCorner) {
		outResultCorner.IfCorner = 1;
		//
		outResultCorner.cornerx = findcornertoolIns->cornerresult.x;
		outResultCorner.cornery = findcornertoolIns->cornerresult.y;
	}
	else {
		outResultCorner.IfCorner = 0;
	}
	return 1;
}


DLL_API bool SetFindCornerInsParameters(MetrologyCornerIns * findcornertoolIns, ParamNamesFindCorner_Ins inParams, std::vector<cv::Vec6d> *inRegions_0, std::vector<cv::Vec6d> *inRegions_1)
{
	//Cv::Vec6d元素定义：CenterX，CenterY，Degrees，Width_SearchLengths，Height_Projections,
	//
	auto& region_0 = (*inRegions_0);
	vector<double> CenterXs_0;
	vector<double> CenterYs_0;
	vector<double> Degrees_0;
	vector<double> Width_SearchLengths_0;
	vector<double> Height_Projections_0;
	for (int i = 0; i < region_0.size(); i++) {
		CenterXs_0.push_back(region_0[i][0]);
		CenterYs_0.push_back(region_0[i][1]);
		Degrees_0.push_back(region_0[i][2]);
		Width_SearchLengths_0.push_back(region_0[i][3]);
		Height_Projections_0.push_back(region_0[i][4]);
	}
	//
	auto& region_1 = (*inRegions_1);
	vector<double> CenterXs_1;
	vector<double> CenterYs_1;
	vector<double> Degrees_1;
	vector<double> Width_SearchLengths_1;
	vector<double> Height_Projections_1;
	for (int i = 0; i < region_1.size(); i++) {
		CenterXs_1.push_back(region_1[i][0]);
		CenterYs_1.push_back(region_1[i][1]);
		Degrees_1.push_back(region_1[i][2]);
		Width_SearchLengths_1.push_back(region_1[i][3]);
		Height_Projections_1.push_back(region_1[i][4]);
	}
	//
	bool flag = findcornertoolIns->set_parameters(inParams, CenterXs_0, CenterYs_0, Degrees_0, Width_SearchLengths_0, Height_Projections_0,
		CenterXs_1, CenterYs_1, Degrees_1, Width_SearchLengths_1, Height_Projections_1);
	return flag;
}












//【4】

DLL_API RUNTYPE CreateFindCircleInsInstance(MetrologyCircleIns *& findcircletoolIns) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	findcircletoolIns = new MetrologyCircleIns();
	//
	return res;
}


DLL_API void DestroyFindCircleInsInstance(MetrologyCircleIns * findcircletoolIns) {
	if (findcircletoolIns != NULL)
		delete findcircletoolIns;
}


DLL_API bool RunFindCircleTool(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr) {
	ccInsFindCircleResult& outResult = *outResultPtr;
	//CxxCaliperResult* ptrToCaliperResult = r.ArrPtrToCaliperResults;

	cv::Mat& ImageInput = *inImage;



	bool flag = findcircletool->run(ImageInput);



	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundCircles = *outResult.VecPtrToFoundCircles;
	VecPtrToFoundCircles.resize(findcircletool->circleResult.size());


	for (int i = 0; i < VecPtrToFoundCircles.size(); i++) {
		VecPtrToFoundCircles[i] = { findcircletool->circleResult[i].center.x,  findcircletool->circleResult[i].center.y, findcircletool->circleResult[i].radius,0 };
		
	}


	//[2.卡尺个数传出]
	outResult.NumCalipers = findcircletool->CaliperResults.size();
	outResult.RMS = findcircletool->RMS;

	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;
	//
	for (int i = 0; i < outResult.NumCalipers; ++i) {
		auto& outResult = *arrPtrToCaliperResults;
		//【结果传出】
		//[1]投影信息
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues = cv::Mat(2, findcircletool->ProjectionFilteredValues[i].size(), CV_64FC1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValues.at<double>(0, j) = findcircletool->ProjectionFilteredValues[i][j];
			ProjectionValues.at<double>(1, j) = findcircletool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findcircletool->EdgePointsAll[i].size(), 6, CV_64FC1);
		for (int j = 0; j < AllEdges.rows; j++) {
			AllEdges.at<double>(j, 0) = findcircletool->EdgePointsAll[i][j].x;
			AllEdges.at<double>(j, 1) = findcircletool->EdgePointsAll[i][j].y;
			AllEdges.at<double>(j, 2) = findcircletool->ContrastsAll[i][j];
			AllEdges.at<double>(j, 3) = findcircletool->PositionsAll[i][j];
			AllEdges.at<double>(j, 4) = findcircletool->PositionXsAll[i][j];
			AllEdges.at<double>(j, 5) = findcircletool->PositionYsAll[i][j];
		}
		//[3]计分函数相关
		int numResults;
		if (findcircletool->m_nIfEdgePair == 0) {
			numResults = findcircletool->EdgePointsAll[i].size();
		}
		else {
			numResults = findcircletool->EdgePairsAll[i].size();
		}
		//
		auto& AllScoresInfo = *outResult.AllScoresInfo;
		if (findcircletool->EachScoresAll[i].size()>0) {
			AllScoresInfo = cv::Mat(numResults, findcircletool->EachScoresAll[i][0].size() + 2, CV_64FC1);
			for (int j = 0; j < numResults; j++) {
				//
				AllScoresInfo.at<double>(j, 0) = findcircletool->IfEdgeSelected[i][j];
				AllScoresInfo.at<double>(j, 1) = findcircletool->ScoresAll[i][j];
				//
				for (int k = 2; k < AllScoresInfo.cols; k++) {
					AllScoresInfo.at<double>(j, k) = findcircletool->EachScoresAll[i][j][k - 2];
				}
			}
		}
		else {
			AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

		}
		//[4]边缘对特有信息
		if (findcircletool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				//
				AllPairEdgeInfos.at<double>(j, 0) = findcircletool->EdgePairsAll[i][j].distance;
				//
				AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge1;
				AllPairEdgeInfos.at<double>(j, 3) = findcircletool->EdgePairsAll[i][j].center.x;
				AllPairEdgeInfos.at<double>(j, 4) = findcircletool->EdgePairsAll[i][j].center.y;
			}
		}
		//
		outResult.Distances = findcircletool->Distances[i];
		outResult.Flag = findcircletool->IfOnCircleresult[i];
		arrPtrToCaliperResults++;
	}
	//
	return flag;
}



DLL_API bool RunFindCircleTool_mappingc(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr,
	double  matrixtransform00, double  matrixtransform01, double  matrixtransform10, double matrixtransform11,
	double translationX, double translationY) {
	ccInsFindCircleResult& outResult = *outResultPtr;
	//CxxCaliperResult* ptrToCaliperResult = r.ArrPtrToCaliperResults;

	cv::Mat& ImageInput = *inImage;




	bool flag = findcircletool->run(ImageInput);



	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundCircles = *outResult.VecPtrToFoundCircles;
	VecPtrToFoundCircles.resize(findcircletool->circleResult.size());


	for (int i = 0; i < VecPtrToFoundCircles.size(); i++) {
		//
		double inputPointx = findcircletool->circleResult[i].center.x;
		double inputPointy = findcircletool->circleResult[i].center.y;

		//
		VecPtrToFoundCircles[i] = { matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX, 
			 matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY,
			findcircletool->circleResult[i].radius * sqrt((matrixtransform00 * matrixtransform00 +
						 matrixtransform10 * matrixtransform10 +
						 matrixtransform01 * matrixtransform01 +
						 matrixtransform11 * matrixtransform11) / 2.0),
			0 };
}


	//[2.卡尺个数传出]
	outResult.NumCalipers = findcircletool->CaliperResults.size();
	outResult.RMS = findcircletool->RMS;

	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;
	//
	for (int i = 0; i < outResult.NumCalipers; ++i) {
		auto& outResult = *arrPtrToCaliperResults;
		//【结果传出】
		//[1]投影信息
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues = cv::Mat(2, findcircletool->ProjectionFilteredValues[i].size(), CV_64FC1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValues.at<double>(0, j) = findcircletool->ProjectionFilteredValues[i][j];
			ProjectionValues.at<double>(1, j) = findcircletool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findcircletool->EdgePointsAll[i].size(), 6, CV_64FC1);
		//映射卡尺起点，以便计算position
		double inputstartx = findcircletool->startPointsAll[i].x;
		double inputstarty = findcircletool->startPointsAll[i].y;
		double outputstartx = matrixtransform00 * inputstartx + matrixtransform01 * inputstarty + translationX;
		double outputstarty = matrixtransform10 * inputstartx + matrixtransform11 * inputstarty + translationY;
		//
		double inputcenterx = findcircletool->centerPointsAll[i].x;
		double inputcentery = findcircletool->centerPointsAll[i].y;
		double outputcenterx = matrixtransform00 * inputcenterx + matrixtransform01 * inputcentery + translationX;
		double outputcentery = matrixtransform10 * inputcenterx + matrixtransform11 * inputcentery + translationY;
		//
		for (int j = 0; j < AllEdges.rows; j++) {
			double inputPointx = findcircletool->EdgePointsAll[i][j].x;
			double inputPointy = findcircletool->EdgePointsAll[i][j].y;
			//
			AllEdges.at<double>(j, 0) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
			AllEdges.at<double>(j, 1) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
			AllEdges.at<double>(j, 2) = findcircletool->ContrastsAll[i][j];
			AllEdges.at<double>(j, 4) = findcircletool->PositionXsAll[i][j];
			AllEdges.at<double>(j, 5) = findcircletool->PositionYsAll[i][j];
			//
			//AllEdges.at<double>(j, 3) = findcircletool->PositionsAll[i][j];
			AllEdges.at<double>(j, 3) = GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(AllEdges.at<double>(j, 0), AllEdges.at<double>(j, 1))) -
				GetPPDistance(cv::Point2d(outputstartx, outputstarty), cv::Point2d(outputcenterx, outputcentery));

		}
		//[3]计分函数相关
		int numResults;
		if (findcircletool->m_nIfEdgePair == 0) {
			numResults = findcircletool->EdgePointsAll[i].size();
		}
		else {
			numResults = findcircletool->EdgePairsAll[i].size();
		}
		//
		auto& AllScoresInfo = *outResult.AllScoresInfo;
		if (findcircletool->EachScoresAll[i].size() > 0) {
			AllScoresInfo = cv::Mat(numResults, findcircletool->EachScoresAll[i][0].size() + 2, CV_64FC1);
			for (int j = 0; j < numResults; j++) {
				//
				AllScoresInfo.at<double>(j, 0) = findcircletool->IfEdgeSelected[i][j];
				AllScoresInfo.at<double>(j, 1) = findcircletool->ScoresAll[i][j];
				//
				for (int k = 2; k < AllScoresInfo.cols; k++) {
					AllScoresInfo.at<double>(j, k) = findcircletool->EachScoresAll[i][j][k - 2];
				}
			}
		}
		else {
			AllScoresInfo = cv::Mat(0, 0, CV_64FC1);

		}
		//[4]边缘对特有信息
		if (findcircletool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				//
				//AllPairEdgeInfos.at<double>(j, 0) = findcircletool->EdgePairsAll[i][j].distance;
				cv::Point2d point0_(AllEdges.at<double>(findcircletool->EdgePairsAll[i][j].indexEdge0, 0), AllEdges.at<double>(findcircletool->EdgePairsAll[i][j].indexEdge0, 1));
				cv::Point2d point1_(AllEdges.at<double>(findcircletool->EdgePairsAll[i][j].indexEdge1, 0), AllEdges.at<double>(findcircletool->EdgePairsAll[i][j].indexEdge1, 1));
				AllPairEdgeInfos.at<double>(j, 0) = GetPPDistance(point0_, point1_);
				//
				AllPairEdgeInfos.at<double>(j, 1) = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfos.at<double>(j, 2) = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge1;
				//
				double inputPointx = findcircletool->EdgePairsAll[i][j].center.x;
				double inputPointy = findcircletool->EdgePairsAll[i][j].center.y;
				AllPairEdgeInfos.at<double>(j, 3) = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
				AllPairEdgeInfos.at<double>(j, 4) = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
			}
		}
		//
		//计算distance
		if (findcircletool->m_nIfEdgePair == 0) {
			if (findcircletool->Distances[i] < 0) {
				outResult.Distances = findcircletool->Distances[i];
			}
			else {
				auto& AllEdges = *outResult.AllEdges;
				for (int z = 0; z < findcircletool->IfEdgeSelected[i].size(); z++) {
					if (findcircletool->IfEdgeSelected[i][z] > 0.5) {
						outResult.Distances =abs( GetPCDistance(AllEdges.at<double>(z, 0),
							AllEdges.at<double>(z, 1),
							InsCircle(VecPtrToFoundCircles[0][0], VecPtrToFoundCircles[0][1], VecPtrToFoundCircles[0][2])));
						break;
					}
				}
			}
		}
		else {
			if (findcircletool->Distances[i] < 0) {
				outResult.Distances = findcircletool->Distances[i];
			}
			else {
				auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
				for (int z = 0; z < findcircletool->IfEdgeSelected[i].size(); z++) {
					if (findcircletool->IfEdgeSelected[i][z] > 0.5) {
						outResult.Distances = abs(GetPCDistance(AllPairEdgeInfos.at<double>(z, 3),
							AllPairEdgeInfos.at<double>(z, 4),
							InsCircle(VecPtrToFoundCircles[0][0], VecPtrToFoundCircles[0][1], VecPtrToFoundCircles[0][2])));
						break;
					}
				}
			}
		}
		//
		///outResult.Distances = findcircletool->Distances[i];
		outResult.Flag = findcircletool->IfOnCircleresult[i];
		arrPtrToCaliperResults++;
	}
	//
	return flag;
}


DLL_API bool SetFindCircleInsParameters(MetrologyCircleIns * findcircletoolIns, ParamNamesFindCircle_Ins inParams, std::vector<cv::Vec6d> *inRegions)
{
	//Cv::Vec6d元素定义：CenterX，CenterY，Degrees，Width_SearchLengths，Height_Projections,
	auto& region = (*inRegions);
	//
	vector<double> CenterXs;
	vector<double> CenterYs;
	vector<double> Degrees;
	vector<double> Width_SearchLengths;
	vector<double> Height_Projections;
	for (int i = 0; i < region.size(); i++) {
		CenterXs.push_back(region[i][0]);
		CenterYs.push_back(region[i][1]);
		Degrees.push_back(region[i][2]);
		Width_SearchLengths.push_back(region[i][3]);
		Height_Projections.push_back(region[i][4]);
	}
	bool flag = findcircletoolIns->set_parameters(inParams, CenterXs, CenterYs, Degrees, Width_SearchLengths, Height_Projections);
	return flag;
}











//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
DLL_API RUNTYPE CreateFindEllipseInsInstance(MetrologyEllipseIns *& findellipsetoolIns) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	findellipsetoolIns = new MetrologyEllipseIns();
	//
	return res;
}


DLL_API void DestroyFindEllipseInsInstance(MetrologyEllipseIns * findellipsetoolIns) {
	if (findellipsetoolIns != NULL)
		delete findellipsetoolIns;
}


DLL_API bool SetFindEllipseInsParameters(MetrologyEllipseIns * findellipsetoolIns, ParamNamesFindEllipse_Ins ParamNamesEllipse, ccInsCalipers getcalipers) {
	vector<double> CenterXs;
	vector<double> CenterYs;
	vector<double> Degrees;
	vector<double> Width_SearchLengths;
	vector<double> Height_Projections;
	for (int i = 0; i < getcalipers.SearchRegionsNum; i++) {
		CenterXs.push_back(getcalipers.CenterXs[i]);
		CenterYs.push_back(getcalipers.CenterYs[i]);
		Degrees.push_back(getcalipers.Degrees[i]);
		Width_SearchLengths.push_back(getcalipers.Width_SearchLengths[i]);
		Height_Projections.push_back(getcalipers.Height_Projections[i]);
	}
	bool flag = findellipsetoolIns->set_parameters(ParamNamesEllipse, CenterXs, CenterYs, Degrees, Width_SearchLengths, Height_Projections);
	return flag;
}


