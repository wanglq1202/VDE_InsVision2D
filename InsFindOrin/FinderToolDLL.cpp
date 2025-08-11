#include"pch.h"
#include "FinderToolDLL.h"
#include "FunctionBase.h"
#include <iostream>
#include <windows.h>

#include <fstream>
//std::ofstream logFile;









//【1】caliper
DLL_API void CreateCaliperInsInstance(CCalipers_Ins *& ccalipergraphic) {
	ccalipergraphic = new CCalipers_Ins();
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

	// 【结果传出】
		//[1]投影信息
	auto& ProjectionValues = *outResult.ProjectionValues;
	ProjectionValues = cv::Mat(2, ccalipergraphic->ProjectionFilteredValues.size(), CV_64FC1);
	double* ProjectionValuesdata0 = ProjectionValues.ptr<double>(0);
	double* ProjectionValuesdata1 = ProjectionValues.ptr<double>(1);
	for (int i = 0; i < ProjectionValues.cols; i++) {
		ProjectionValuesdata0[i] = ccalipergraphic->ProjectionFilteredValues[i];
		ProjectionValuesdata1[i] = ccalipergraphic->GradientValues[i];
	}
	//[2]全部取点位置信息
	auto& AllEdges = *outResult.AllEdges;
	AllEdges = cv::Mat(ccalipergraphic->EdgePointsAll.size(), 6, CV_64FC1);
	for (int i = 0; i < AllEdges.rows; i++) {
		double* AllEdgesdata = AllEdges.ptr<double>(i);
		AllEdgesdata[0] = ccalipergraphic->EdgePointsAll[i].x;
		AllEdgesdata[1] = ccalipergraphic->EdgePointsAll[i].y;
		AllEdgesdata[2] = ccalipergraphic->ContrastsAll[i];
		AllEdgesdata[3] = ccalipergraphic->PositionsAll[i];
		AllEdgesdata[4] = ccalipergraphic->PositionXsAll[i];
		AllEdgesdata[5] = ccalipergraphic->PositionYsAll[i];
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
	auto& AllScoresInfo = *outResult.AllScoresInfos;
	AllScoresInfo = cv::Mat(numResults, 6 + 2, CV_64FC1);
	if (ccalipergraphic->m_nIfEdgePair == 0) {
		for (int i = 0; i < numResults; i++) {
			double* AllScoresInfodata = AllScoresInfo.ptr<double>(i);
			//
			AllScoresInfodata[0] = ccalipergraphic->IfEdgeSelected[i];
			AllScoresInfodata[1] = ccalipergraphic->ScoresAll[i];
			//
			AllScoresInfodata[2] = ccalipergraphic->ScoresConstrastAll[i];
			AllScoresInfodata[3] = ccalipergraphic->ScoresPositionPosiAll[i];
			AllScoresInfodata[4] = ccalipergraphic->ScoresPositionNegAll[i];
			AllScoresInfodata[5] = ccalipergraphic->ScoresPositionAll[i];
		}
	}
	else {
		for (int i = 0; i < numResults; i++) {
			double* AllScoresInfodata = AllScoresInfo.ptr<double>(i);
			//
			AllScoresInfodata[0] = ccalipergraphic->IfEdgeSelected[i];
			AllScoresInfodata[1] = ccalipergraphic->ScoresAll[i];
			//
			AllScoresInfodata[2] = ccalipergraphic->ScoresConstrastAll[i];
			AllScoresInfodata[3] = ccalipergraphic->ScoresPositionPosiAll[i];
			AllScoresInfodata[4] = ccalipergraphic->ScoresPositionNegAll[i];
			AllScoresInfodata[5] = ccalipergraphic->ScoresPositionAll[i];
			//
			AllScoresInfodata[6] = ccalipergraphic->ScoresSizeDiffPairAll[i];
			AllScoresInfodata[7] = ccalipergraphic->ScoresSizePairAll[i];
		}
	}
	//[4]边缘对特有信息
	if (ccalipergraphic->m_nIfEdgePair == 1) {
		auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
		AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
		//
		for (int i = 0; i < numResults; i++) {
			double* AllPairEdgeInfosdata = AllPairEdgeInfos.ptr<double>(i);
			//
			AllPairEdgeInfosdata[0] = ccalipergraphic->EdgePairs[i].distance;
			//
			AllPairEdgeInfosdata[1] = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge0;
			AllPairEdgeInfosdata[2] = 0.5 + ccalipergraphic->EdgePairs[i].indexEdge1;
			AllPairEdgeInfosdata[3] = ccalipergraphic->EdgePairs[i].center.x;
			AllPairEdgeInfosdata[4] = ccalipergraphic->EdgePairs[i].center.y;
		}
	}
	//[5]其他
	outResult.Distances = -1;
	outResult.Flag = -1;
	return;
}






//【2】findline

DLL_API void CreateFindLineInsInstance(MetrologyLineIns *& findlinetoolIns) {
	findlinetoolIns = new MetrologyLineIns();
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


	//if (findlinetool->m_nIgnorePointsnum==3) {
	//	logFile.open("D:/uncalibration2.5testimage/dll_log.txt", std::ios::out | std::ios::app);
	//	logFile <<"角度："<<to_string(findlinetool->lineResult[0].angle) << endl;
	//	logFile <<to_string(findlinetool->lineResult[0].angle) << endl;
	//}


	//[2.卡尺个数传出]
	outResult.NumCalipers = findlinetool->CaliperResults.size();
	outResult.RMS = findlinetool->RMS;
	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;


	for (int i = 0; i < outResult.NumCalipers; ++i) {
		auto& outResult = *arrPtrToCaliperResults;
		//【结果传出】
		//[1]投影信息
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues = cv::Mat(2, findlinetool->ProjectionFilteredValues[i].size(), CV_64FC1);
		double* ProjectionValuesdata0 = ProjectionValues.ptr<double>(0);
		double* ProjectionValuesdata1 = ProjectionValues.ptr<double>(1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValuesdata0[j] = findlinetool->ProjectionFilteredValues[i][j];
			ProjectionValuesdata1[j] = findlinetool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findlinetool->EdgePointsAll[i].size(), 6, CV_64FC1);
		for (int j = 0; j < AllEdges.rows; j++) {
			double* AllEdgesdata = AllEdges.ptr<double>(j);
			//
			AllEdgesdata[0] = findlinetool->EdgePointsAll[i][j].x;
			AllEdgesdata[1] = findlinetool->EdgePointsAll[i][j].y;
			AllEdgesdata[2] = findlinetool->ContrastsAll[i][j];
			AllEdgesdata[3] = findlinetool->PositionsAll[i][j];
			AllEdgesdata[4] = findlinetool->PositionXsAll[i][j];
			AllEdgesdata[5] = findlinetool->PositionYsAll[i][j];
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
		auto& AllScoresInfo = *outResult.AllScoresInfos;
		AllScoresInfo = cv::Mat(numResults, 6 + 2, CV_64FC1);
		if (findlinetool->m_nIfEdgePair == 0) {
			for (int j = 0; j < numResults; j++) {
				double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
				//
				AllScoresInfodata[0] = findlinetool->IfEdgeSelected[i][j];
				AllScoresInfodata[1] = findlinetool->ScoresAll[i][j];
				//
				AllScoresInfodata[2] = findlinetool->ScoresConstrastAll[i][j];
				AllScoresInfodata[3] = findlinetool->ScoresPositionPosiAll[i][j];
				AllScoresInfodata[4] = findlinetool->ScoresPositionNegAll[i][j];
				AllScoresInfodata[5] = findlinetool->ScoresPositionAll[i][j];
			}
		}
		else {
			for (int j = 0; j < numResults; j++) {
				double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
				//
				AllScoresInfodata[0] = findlinetool->IfEdgeSelected[i][j];
				AllScoresInfodata[1] = findlinetool->ScoresAll[i][j];
				//
				AllScoresInfodata[2] = findlinetool->ScoresConstrastAll[i][j];
				AllScoresInfodata[3] = findlinetool->ScoresPositionPosiAll[i][j];
				AllScoresInfodata[4] = findlinetool->ScoresPositionNegAll[i][j];
				AllScoresInfodata[5] = findlinetool->ScoresPositionAll[i][j];
				//
				AllScoresInfodata[6] = findlinetool->ScoresSizeDiffPairAll[i][j];
				AllScoresInfodata[7] = findlinetool->ScoresSizePairAll[i][j];
			}
		}
		//[4]边缘对特有信息
		if (findlinetool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				double* AllPairEdgeInfosdata = AllPairEdgeInfos.ptr<double>(j);
				//
				AllPairEdgeInfosdata[0] = findlinetool->EdgePairsAll[i][j].distance;
				//
				AllPairEdgeInfosdata[1] = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfosdata[2] = 0.5 + findlinetool->EdgePairsAll[i][j].indexEdge1;
				AllPairEdgeInfosdata[3] = findlinetool->EdgePairsAll[i][j].center.x;
				AllPairEdgeInfosdata[4] = findlinetool->EdgePairsAll[i][j].center.y;
			}
		}
		//
		outResult.Distances = findlinetool->Distances[i];
		outResult.Flag = findlinetool->IfOnLineresult[i];
		arrPtrToCaliperResults++;
	}

	return flag;
}



//【3】findcorner

DLL_API void CreateFindCornerInsInstance(MetrologyCornerIns *& findcornertoolIns) {
	findcornertoolIns = new MetrologyCornerIns();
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
		//
		auto& VecPtrToFoundLines = *outResultLine0.VecPtrToFoundLines;
		VecPtrToFoundLines.resize(findcornertoolIns->findlinetool0.lineResult.size());
		auto& VecPtrToFoundSegments = *outResultLine0.VecPtrToFoundSegments;
		VecPtrToFoundSegments.resize(findcornertoolIns->findlinetool0.lineResult.size());
		for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
			VecPtrToFoundLines[i] = { findcornertoolIns->findlinetool0.lineResult[i].start.x,  findcornertoolIns->findlinetool0.lineResult[i].start.y, findcornertoolIns->findlinetool0.lineResult[i].angle,0 };
			VecPtrToFoundSegments[i] = { findcornertoolIns->findlinetool0.linesegmentResult[i].start.x,findcornertoolIns->findlinetool0.linesegmentResult[i].start.y
										,  findcornertoolIns->findlinetool0.linesegmentResult[i].end.x,  findcornertoolIns->findlinetool0.linesegmentResult[i].end.y };
		}
		//
		outResultLine0.NumCalipers = findcornertoolIns->findlinetool0.CaliperResults.size();
		outResultLine0.RMS = findcornertoolIns->findlinetool0.RMS;
		//
		ccInsCaliperResult* arrPtrToCaliperResults = outResultLine0.ArrPtrToCaliperResults;
		for (int i = 0; i < outResultLine0.NumCalipers; ++i) {
			auto& outResultLine0 = *arrPtrToCaliperResults;
			//【结果传出】
		   //[1]投影信息
			auto& ProjectionValues = *outResultLine0.ProjectionValues;
			ProjectionValues = cv::Mat(2, findcornertoolIns->findlinetool0.ProjectionFilteredValues[i].size(), CV_64FC1);
			double* ProjectionValuesdata0 = ProjectionValues.ptr<double>(0);
			double* ProjectionValuesdata1 = ProjectionValues.ptr<double>(1);
			for (int j = 0; j < ProjectionValues.cols; j++) {
				ProjectionValuesdata0[j] = findcornertoolIns->findlinetool0.ProjectionFilteredValues[i][j];
				ProjectionValuesdata1[j] = findcornertoolIns->findlinetool0.GradientValues[i][j];
			}
			//[2]全部取点位置信息
			auto& AllEdges = *outResultLine0.AllEdges;
			AllEdges = cv::Mat(findcornertoolIns->findlinetool0.EdgePointsAll[i].size(), 6, CV_64FC1);
			for (int j = 0; j < AllEdges.rows; j++) {
				double* AllEdgesdata = AllEdges.ptr<double>(j);
				//
				AllEdgesdata[0] = findcornertoolIns->findlinetool0.EdgePointsAll[i][j].x;
				AllEdgesdata[1] = findcornertoolIns->findlinetool0.EdgePointsAll[i][j].y;
				AllEdgesdata[2] = findcornertoolIns->findlinetool0.ContrastsAll[i][j];
				AllEdgesdata[3] = findcornertoolIns->findlinetool0.PositionsAll[i][j];
				AllEdgesdata[4] = findcornertoolIns->findlinetool0.PositionXsAll[i][j];
				AllEdgesdata[5] = findcornertoolIns->findlinetool0.PositionYsAll[i][j];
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
			auto& AllScoresInfo = *outResultLine0.AllScoresInfos;
			AllScoresInfo = cv::Mat(numResults, 6 + 2, CV_64FC1);
			if (findcornertoolIns->findlinetool0.m_nIfEdgePair == 0) {
				for (int j = 0; j < numResults; j++) {
					double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
					//
					AllScoresInfodata[0] = findcornertoolIns->findlinetool0.IfEdgeSelected[i][j];
					AllScoresInfodata[1] = findcornertoolIns->findlinetool0.ScoresAll[i][j];
					//
					AllScoresInfodata[2] = findcornertoolIns->findlinetool0.ScoresConstrastAll[i][j];
					AllScoresInfodata[3] = findcornertoolIns->findlinetool0.ScoresPositionPosiAll[i][j];
					AllScoresInfodata[4] = findcornertoolIns->findlinetool0.ScoresPositionNegAll[i][j];
					AllScoresInfodata[5] = findcornertoolIns->findlinetool0.ScoresPositionAll[i][j];
				}
			}
			else {
				for (int j = 0; j < numResults; j++) {
					double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
					//
					AllScoresInfodata[0] = findcornertoolIns->findlinetool0.IfEdgeSelected[i][j];
					AllScoresInfodata[1] = findcornertoolIns->findlinetool0.ScoresAll[i][j];
					//
					AllScoresInfodata[2] = findcornertoolIns->findlinetool0.ScoresConstrastAll[i][j];
					AllScoresInfodata[3] = findcornertoolIns->findlinetool0.ScoresPositionPosiAll[i][j];
					AllScoresInfodata[4] = findcornertoolIns->findlinetool0.ScoresPositionNegAll[i][j];
					AllScoresInfodata[5] = findcornertoolIns->findlinetool0.ScoresPositionAll[i][j];
					//
					AllScoresInfodata[6] = findcornertoolIns->findlinetool0.ScoresSizeDiffPairAll[i][j];
					AllScoresInfodata[7] = findcornertoolIns->findlinetool0.ScoresSizePairAll[i][j];
				}
			}
			//[4]边缘对特有信息
			if (findcornertoolIns->findlinetool0.m_nIfEdgePair == 1) {
				auto& AllPairEdgeInfos = *outResultLine0.AllPairEdgeInfos;
				AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
				//
				for (int j = 0; j < numResults; j++) {
					double* AllPairEdgeInfosdata = AllPairEdgeInfos.ptr<double>(j);
					//
					AllPairEdgeInfosdata[0] = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].distance;
					//
					AllPairEdgeInfosdata[1] = 0.5 + findcornertoolIns->findlinetool0.EdgePairsAll[i][j].indexEdge0;
					AllPairEdgeInfosdata[2] = 0.5 + findcornertoolIns->findlinetool0.EdgePairsAll[i][j].indexEdge1;
					AllPairEdgeInfosdata[3] = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].center.x;
					AllPairEdgeInfosdata[4] = findcornertoolIns->findlinetool0.EdgePairsAll[i][j].center.y;
				}
			}
			//
			//
			outResultLine0.Distances = findcornertoolIns->findlinetool0.Distances[i];
			outResultLine0.Flag = findcornertoolIns->findlinetool0.IfOnLineresult[i];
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
		//
		auto& VecPtrToFoundLines = *outResultLine1.VecPtrToFoundLines;
		VecPtrToFoundLines.resize(findcornertoolIns->findlinetool1.lineResult.size());
		auto& VecPtrToFoundSegments = *outResultLine1.VecPtrToFoundSegments;
		VecPtrToFoundSegments.resize(findcornertoolIns->findlinetool1.lineResult.size());
		for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
			VecPtrToFoundLines[i] = { findcornertoolIns->findlinetool1.lineResult[i].start.x,  findcornertoolIns->findlinetool1.lineResult[i].start.y, findcornertoolIns->findlinetool1.lineResult[i].angle,0 };
			VecPtrToFoundSegments[i] = { findcornertoolIns->findlinetool1.linesegmentResult[i].start.x,findcornertoolIns->findlinetool1.linesegmentResult[i].start.y
										,  findcornertoolIns->findlinetool1.linesegmentResult[i].end.x,  findcornertoolIns->findlinetool1.linesegmentResult[i].end.y };
		}
		//
		outResultLine1.NumCalipers = findcornertoolIns->findlinetool1.CaliperResults.size();
		outResultLine1.RMS = findcornertoolIns->findlinetool1.RMS;
		//
		ccInsCaliperResult* arrPtrToCaliperResults = outResultLine1.ArrPtrToCaliperResults;
		for (int i = 0; i < outResultLine1.NumCalipers; ++i) {
			auto& outResultLine1 = *arrPtrToCaliperResults;
			//【结果传出】
		   //[1]投影信息
			auto& ProjectionValues = *outResultLine1.ProjectionValues;
			ProjectionValues = cv::Mat(2, findcornertoolIns->findlinetool1.ProjectionFilteredValues[i].size(), CV_64FC1);
			double* ProjectionValuesdata0 = ProjectionValues.ptr<double>(0);
			double* ProjectionValuesdata1 = ProjectionValues.ptr<double>(1);
			for (int j = 0; j < ProjectionValues.cols; j++) {
				ProjectionValuesdata0[j] = findcornertoolIns->findlinetool1.ProjectionFilteredValues[i][j];
				ProjectionValuesdata1[j] = findcornertoolIns->findlinetool1.GradientValues[i][j];
			}
			//[2]全部取点位置信息
			auto& AllEdges = *outResultLine1.AllEdges;
			AllEdges = cv::Mat(findcornertoolIns->findlinetool1.EdgePointsAll[i].size(), 6, CV_64FC1);
			for (int j = 0; j < AllEdges.rows; j++) {
				double* AllEdgesdata = AllEdges.ptr<double>(j);
				//
				AllEdgesdata[0] = findcornertoolIns->findlinetool1.EdgePointsAll[i][j].x;
				AllEdgesdata[1] = findcornertoolIns->findlinetool1.EdgePointsAll[i][j].y;
				AllEdgesdata[2] = findcornertoolIns->findlinetool1.ContrastsAll[i][j];
				AllEdgesdata[3] = findcornertoolIns->findlinetool1.PositionsAll[i][j];
				AllEdgesdata[4] = findcornertoolIns->findlinetool1.PositionXsAll[i][j];
				AllEdgesdata[5] = findcornertoolIns->findlinetool1.PositionYsAll[i][j];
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
			auto& AllScoresInfo = *outResultLine1.AllScoresInfos;
			AllScoresInfo = cv::Mat(numResults, 6 + 2, CV_64FC1);
			if (findcornertoolIns->findlinetool1.m_nIfEdgePair == 0) {
				for (int j = 0; j < numResults; j++) {
					double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
					//
					AllScoresInfodata[0] = findcornertoolIns->findlinetool1.IfEdgeSelected[i][j];
					AllScoresInfodata[1] = findcornertoolIns->findlinetool1.ScoresAll[i][j];
					//
					AllScoresInfodata[2] = findcornertoolIns->findlinetool1.ScoresConstrastAll[i][j];
					AllScoresInfodata[3] = findcornertoolIns->findlinetool1.ScoresPositionPosiAll[i][j];
					AllScoresInfodata[4] = findcornertoolIns->findlinetool1.ScoresPositionNegAll[i][j];
					AllScoresInfodata[5] = findcornertoolIns->findlinetool1.ScoresPositionAll[i][j];
				}
			}
			else {
				for (int j = 0; j < numResults; j++) {
					double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
					//
					AllScoresInfodata[0] = findcornertoolIns->findlinetool1.IfEdgeSelected[i][j];
					AllScoresInfodata[1] = findcornertoolIns->findlinetool1.ScoresAll[i][j];
					//
					AllScoresInfodata[2] = findcornertoolIns->findlinetool1.ScoresConstrastAll[i][j];
					AllScoresInfodata[3] = findcornertoolIns->findlinetool1.ScoresPositionPosiAll[i][j];
					AllScoresInfodata[4] = findcornertoolIns->findlinetool1.ScoresPositionNegAll[i][j];
					AllScoresInfodata[5] = findcornertoolIns->findlinetool1.ScoresPositionAll[i][j];
					//
					AllScoresInfodata[6] = findcornertoolIns->findlinetool1.ScoresSizeDiffPairAll[i][j];
					AllScoresInfodata[7] = findcornertoolIns->findlinetool1.ScoresSizePairAll[i][j];
				}
			}
			//[4]边缘对特有信息
			if (findcornertoolIns->findlinetool1.m_nIfEdgePair == 1) {
				auto& AllPairEdgeInfos = *outResultLine1.AllPairEdgeInfos;
				AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
				//
				for (int j = 0; j < numResults; j++) {
					double* AllPairEdgeInfosdata = AllPairEdgeInfos.ptr<double>(j);
					//
					AllPairEdgeInfosdata[0] = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].distance;
					//
					AllPairEdgeInfosdata[1] = 0.5 + findcornertoolIns->findlinetool1.EdgePairsAll[i][j].indexEdge0;
					AllPairEdgeInfosdata[2] = 0.5 + findcornertoolIns->findlinetool1.EdgePairsAll[i][j].indexEdge1;
					AllPairEdgeInfosdata[3] = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].center.x;
					AllPairEdgeInfosdata[4] = findcornertoolIns->findlinetool1.EdgePairsAll[i][j].center.y;
				}
			}
			//
			//
			outResultLine1.Distances = findcornertoolIns->findlinetool1.Distances[i];
			outResultLine1.Flag = findcornertoolIns->findlinetool1.IfOnLineresult[i];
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

DLL_API void CreateFindCircleInsInstance(MetrologyCircleIns *& findcircletoolIns) {
	findcircletoolIns = new MetrologyCircleIns();
}


DLL_API void DestroyFindCircleInsInstance(MetrologyCircleIns * findcircletoolIns) {
	if (findcircletoolIns != NULL)
		delete findcircletoolIns;
}


DLL_API bool RunFindCircleTool(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr) {
	ccInsFindCircleResult& outResult = *outResultPtr;
	//CxxCaliperResult* ptrToCaliperResult = r.ArrPtrToCaliperResults;

	cv::Mat& ImageInput = *inImage;





	////测试代码：
	//Mat display;
	//vector<Mat> images= { ImageInput ,ImageInput ,ImageInput };
	//merge(images, display);
	//for (int i = 0; i < findcircletool->calipersInputins.size();i++) {
	//	cv::RotatedRect rect;
	//	rect.center.x = findcircletool->calipersInputins[i].CenterX;
	//	rect.center.y= findcircletool->calipersInputins[i].CenterY;
	//	rect.size.width = findcircletool->calipersInputins[i].Width_SearchLength;
	//	rect.size.height = findcircletool->calipersInputins[i].Height_Projection;
	//	rect.angle = RAD2DEG(findcircletool->calipersInputins[i].Angle);
	//	//
	//	DrawRectangle_color(display, rect,Scalar(0,0,i*30),1);
	//}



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
		double* ProjectionValuesdata0 = ProjectionValues.ptr<double>(0);
		double* ProjectionValuesdata1 = ProjectionValues.ptr<double>(1);
		for (int j = 0; j < ProjectionValues.cols; j++) {
			ProjectionValuesdata0[j] = findcircletool->ProjectionFilteredValues[i][j];
			ProjectionValuesdata1[j] = findcircletool->GradientValues[i][j];
		}
		//[2]全部取点位置信息
		auto& AllEdges = *outResult.AllEdges;
		AllEdges = cv::Mat(findcircletool->EdgePointsAll[i].size(), 6, CV_64FC1);
		for (int j = 0; j < AllEdges.rows; j++) {
			double* AllEdgesdata = AllEdges.ptr<double>(j);
			//
			AllEdgesdata[0] = findcircletool->EdgePointsAll[i][j].x;
			AllEdgesdata[1] = findcircletool->EdgePointsAll[i][j].y;
			AllEdgesdata[2] = findcircletool->ContrastsAll[i][j];
			AllEdgesdata[3] = findcircletool->PositionsAll[i][j];
			AllEdgesdata[4] = findcircletool->PositionXsAll[i][j];
			AllEdgesdata[5] = findcircletool->PositionYsAll[i][j];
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
		auto& AllScoresInfo = *outResult.AllScoresInfos;
		AllScoresInfo = cv::Mat(numResults, 6 + 2, CV_64FC1);
		if (findcircletool->m_nIfEdgePair == 0) {
			for (int j = 0; j < numResults; j++) {
				double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
				//
				AllScoresInfodata[0] = findcircletool->IfEdgeSelected[i][j];
				AllScoresInfodata[1] = findcircletool->ScoresAll[i][j];
				//
				AllScoresInfodata[2] = findcircletool->ScoresConstrastAll[i][j];
				AllScoresInfodata[3] = findcircletool->ScoresPositionPosiAll[i][j];
				AllScoresInfodata[4] = findcircletool->ScoresPositionNegAll[i][j];
				AllScoresInfodata[5] = findcircletool->ScoresPositionAll[i][j];
			}
		}
		else {
			for (int j = 0; j < numResults; j++) {
				double* AllScoresInfodata = AllScoresInfo.ptr<double>(j);
				//
				AllScoresInfodata[0] = findcircletool->IfEdgeSelected[i][j];
				AllScoresInfodata[1] = findcircletool->ScoresAll[i][j];
				//
				AllScoresInfodata[2] = findcircletool->ScoresConstrastAll[i][j];
				AllScoresInfodata[3] = findcircletool->ScoresPositionPosiAll[i][j];
				AllScoresInfodata[4] = findcircletool->ScoresPositionNegAll[i][j];
				AllScoresInfodata[5] = findcircletool->ScoresPositionAll[i][j];
				//
				AllScoresInfodata[6] = findcircletool->ScoresSizeDiffPairAll[i][j];
				AllScoresInfodata[7] = findcircletool->ScoresSizePairAll[i][j];
			}
		}
		//[4]边缘对特有信息
		if (findcircletool->m_nIfEdgePair == 1) {
			auto& AllPairEdgeInfos = *outResult.AllPairEdgeInfos;
			AllPairEdgeInfos = cv::Mat(numResults, 5, CV_64FC1);
			//
			for (int j = 0; j < numResults; j++) {
				double* AllPairEdgeInfosdata = AllPairEdgeInfos.ptr<double>(j);
				//
				AllPairEdgeInfosdata[0] = findcircletool->EdgePairsAll[i][j].distance;
				//
				AllPairEdgeInfosdata[1] = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge0;
				AllPairEdgeInfosdata[2] = 0.5 + findcircletool->EdgePairsAll[i][j].indexEdge1;
				AllPairEdgeInfosdata[3] = findcircletool->EdgePairsAll[i][j].center.x;
				AllPairEdgeInfosdata[4] = findcircletool->EdgePairsAll[i][j].center.y;
			}
		}
		//
		outResult.Distances = findcircletool->Distances[i];
		outResult.Flag = findcircletool->IfOnCircleresult[i];
		arrPtrToCaliperResults++;
	}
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
DLL_API void CreateFindEllipseInsInstance(MetrologyEllipseIns *& findellipsetoolIns) {
	findellipsetoolIns = new MetrologyEllipseIns();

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


