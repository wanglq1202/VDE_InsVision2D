#include"pch.h"
#include "FinderToolDLL.h"



//【5】caliper【visionpro风格】



DLL_API void CreateCaliperInsInstance(CCalipers_Ins *& ccalipergraphic) {
	ccalipergraphic = new CCalipers_Ins();
}


DLL_API void DestroyCaliperInsInstance(CCalipers_Ins * ccalipergraphic) {
	if (ccalipergraphic != NULL)
		delete ccalipergraphic;
}





DLL_API void RunCaliperInsTool(CCalipers_Ins * ccalipergraphic, Mat* inImage, ccInsCaliperResult* outResultPtr)
{
	ccInsCaliperResult& outResult = *outResultPtr;

	Mat& ImageInput = *inImage;
	ccalipergraphic->run(ImageInput);

	// 【结果传出】
	// [1.灰度投影信息]
	auto& ProjectionValues = *outResult.ProjectionValues;
	ProjectionValues.resize(ccalipergraphic->ProjectionFilteredValues.size());
	for (int i = 0; i < ProjectionValues.size();i++) {
		ProjectionValues[i] = { ccalipergraphic->ProjectionFilteredValues[i] , ccalipergraphic->GradientValues[i] };
		//ProjectionValues[i][0] = ccalipergraphic->ProjectionFilteredValues[i];
		//ProjectionValues[i][1] = ccalipergraphic->GradientValues[i];
	}


	// [2.全部取点信息]
	auto& AllEdges = *outResult.AllEdges;
	AllEdges.resize(ccalipergraphic->EdgePointsAll.size());
	auto& AllScores = *outResult.AllScores;
	AllScores.resize(ccalipergraphic->EdgePointsAll.size());
	auto& AllPairScores = *outResult.AllPairScores;
	AllPairScores.resize(ccalipergraphic->EdgePointsAll.size());
	auto& AllIfSelected = *outResult.IfSelect;
	AllIfSelected.resize(ccalipergraphic->EdgePointsAll.size());
	for (int i = 0; i < AllEdges.size(); i++) {
		AllEdges[i] = { ccalipergraphic->EdgePointsAll[i].x ,ccalipergraphic->EdgePointsAll[i].y, ccalipergraphic->ContrastsAll[i],ccalipergraphic->PositionsAll[i],ccalipergraphic->PositionXsAll[i],ccalipergraphic->PositionYsAll[i] };
		AllScores[i] = { ccalipergraphic->ScoresAll[i], ccalipergraphic->ScoresConstrastAll[i],ccalipergraphic->ScoresPositionPosiAll[i],ccalipergraphic->ScoresPositionNegAll[i],ccalipergraphic->ScoresPositionAll[i],-1 };
		AllPairScores[i] = { ccalipergraphic->ScoresAll[i], ccalipergraphic->ScoresPositionPairAll[i],ccalipergraphic->ScoresPositionPairNegAll[i],ccalipergraphic->ScoresSizeDiffPairAll[i],ccalipergraphic->ScoresSizeDiffPairAsymAll[i],ccalipergraphic->ScoresSizePairAll[i],ccalipergraphic->ScoresStrobePairAll[i],-1 };
		AllIfSelected[i] = { ccalipergraphic->IfEdgeSelected[i],-1 };
	}


	//
	outResult.Distances = -1;
	outResult.Flag = -1;
	return;
}






//2023-07-15test
DLL_API bool SetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ParamNamesCaliper_Ins inParams, std::vector<cv::Vec6d> *inRegions)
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
	bool flag = ccalipergraphic->set_parameters(inParams, CenterXs, CenterYs, Degrees, Width_SearchLengths, Height_Projections);
	return flag;
}




//【6】findline【visionpro风格】

DLL_API void CreateFindLineInsInstance(MetrologyLineIns *& findlinetoolIns) {
	findlinetoolIns = new MetrologyLineIns();
}

DLL_API void DestroyFindLineInsInstance(MetrologyLineIns * findlinetoolIns) {
	if (findlinetoolIns != NULL)
		delete findlinetoolIns;
}




DLL_API bool RunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat* inImage, ccInsFindLineResult* outResultPtr) {
	ccInsFindLineResult& outResult = *outResultPtr;

	Mat& ImageInput = *inImage;


	bool flag = findlinetool->run(ImageInput);

	// 【结果传出】
	// [1.直线、线段结果传出]
	auto& VecPtrToFoundLines = *outResult.VecPtrToFoundLines;
	VecPtrToFoundLines.resize(findlinetool->lineResult.size());

	auto& VecPtrToFoundSegments = *outResult.VecPtrToFoundSegments;
	VecPtrToFoundSegments.resize(findlinetool->lineResult.size());

	
	for (int i = 0; i < VecPtrToFoundLines.size(); i++) {
		VecPtrToFoundLines[i] = { findlinetool->lineResult[i].start.x,  findlinetool->lineResult[i].start.y, findlinetool->lineResult[i].angle,0 };
		cv::Point2d end = findlinetool->lineResult[i].getEnd();
		VecPtrToFoundSegments[i] = { findlinetool->lineResult[i].start.x,  findlinetool->lineResult[i].start.y,  end.x,  end.y };

	}


	//[2.卡尺个数传出]
	outResult.NumCalipers = findlinetool->CaliperResults.size();
	outResult.RMS = findlinetool->RMS;
	//[3.解析卡尺结果]
	ccInsCaliperResult* arrPtrToCaliperResults = outResult.ArrPtrToCaliperResults;


	for (int i = 0; i < outResult.NumCalipers; ++i) {

		auto& outResult = *arrPtrToCaliperResults;

		// [1.灰度投影信息]
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues.resize(findlinetool->ProjectionFilteredValues[i].size());
		for (int j = 0; j < ProjectionValues.size(); j++) {
			ProjectionValues[j] = { findlinetool->ProjectionFilteredValues[i][j] , findlinetool->GradientValues[i][j] };
		}


		// [2.全部取点信息]
		auto& AllEdges = *outResult.AllEdges;
		auto& AllScores = *outResult.AllScores;
		auto& AllPairScores = *outResult.AllPairScores;
		auto& AllIfSelected = *outResult.IfSelect;


		AllEdges.resize(findlinetool->EdgePointsAll[i].size());
		AllScores.resize(findlinetool->EdgePointsAll[i].size());
		AllPairScores.resize(findlinetool->EdgePointsAll[i].size());
		AllIfSelected.resize(findlinetool->EdgePointsAll[i].size());

		for (int j = 0; j < AllEdges.size(); j++) {
			AllEdges[j] = { findlinetool->EdgePointsAll[i][j].x ,findlinetool->EdgePointsAll[i][j].y, findlinetool->ContrastsAll[i][j],findlinetool->PositionsAll[i][j],findlinetool->PositionXsAll[i][j],findlinetool->PositionYsAll[i][j] };
			AllScores[j] = { findlinetool->ScoresAll[i][j],findlinetool->ScoresConstrastAll[i][j],findlinetool->ScoresPositionPosiAll[i][j],findlinetool->ScoresPositionNegAll[i][j],findlinetool->ScoresPositionAll[i][j],-1  };
			AllPairScores[j] = { findlinetool->ScoresPositionPairAll[i][j],findlinetool->ScoresPositionPairNegAll[i][j],findlinetool->ScoresSizeDiffPairAll[i][j],findlinetool->ScoresSizeDiffPairAsymAll[i][j],findlinetool->ScoresSizePairAll[i][j],findlinetool->ScoresStrobePairAll[i][j],-1 };
			AllIfSelected[j] = { findlinetool->IfEdgeSelected[i][j],-1 };
		}

		
		//
		outResult.Distances = findlinetool->Distances[i];
		outResult.Flag = findlinetool->IfOnLineresult[i];


		arrPtrToCaliperResults++;
	}

	return flag;
}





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












//【7】

DLL_API void CreateFindCircleInsInstance(MetrologyCircleIns *& findcircletoolIns) {
	findcircletoolIns = new MetrologyCircleIns();
}
DLL_API void DestroyFindCircleInsInstance(MetrologyCircleIns * findcircletoolIns) {
	if (findcircletoolIns != NULL)
		delete findcircletoolIns;
}




// 模拟RunFineLine函数
DLL_API bool RunFindCircleTool(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr) {
	ccInsFindCircleResult& outResult = *outResultPtr;
	//CxxCaliperResult* ptrToCaliperResult = r.ArrPtrToCaliperResults;

	Mat& ImageInput = *inImage;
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


	for (int i = 0; i < outResult.NumCalipers; ++i) {

		auto& outResult = *arrPtrToCaliperResults;

		// [1.灰度投影信息]
		auto& ProjectionValues = *outResult.ProjectionValues;
		ProjectionValues.resize(findcircletool->ProjectionFilteredValues[i].size());
		for (int j = 0; j < ProjectionValues.size(); j++) {
			ProjectionValues[j] = { findcircletool->ProjectionFilteredValues[i][j] , findcircletool->GradientValues[i][j] };
		}


		// [2.全部取点信息]
		auto& AllEdges = *outResult.AllEdges;
		auto& AllScores = *outResult.AllScores;
		auto& AllPairScores = *outResult.AllPairScores;
		auto& AllIfSelected = *outResult.IfSelect;


		AllEdges.resize(findcircletool->EdgePointsAll[i].size());
		AllScores.resize(findcircletool->EdgePointsAll[i].size());
		AllPairScores.resize(findcircletool->EdgePointsAll[i].size());
		AllIfSelected.resize(findcircletool->EdgePointsAll[i].size());

		for (int j = 0; j < AllEdges.size(); j++) {
			AllEdges[j] = { findcircletool->EdgePointsAll[i][j].x ,findcircletool->EdgePointsAll[i][j].y, findcircletool->ContrastsAll[i][j],findcircletool->PositionsAll[i][j],findcircletool->PositionXsAll[i][j],findcircletool->PositionYsAll[i][j] };
			AllScores[j] = { findcircletool->ScoresAll[i][j],findcircletool->ScoresConstrastAll[i][j],findcircletool->ScoresPositionPosiAll[i][j],findcircletool->ScoresPositionNegAll[i][j],findcircletool->ScoresPositionAll[i][j],-1 };
			AllPairScores[j] = { findcircletool->ScoresPositionPairAll[i][j],findcircletool->ScoresPositionPairNegAll[i][j],findcircletool->ScoresSizeDiffPairAll[i][j],findcircletool->ScoresSizeDiffPairAsymAll[i][j],findcircletool->ScoresSizePairAll[i][j],findcircletool->ScoresStrobePairAll[i][j],-1 };
			AllIfSelected[j] = { findcircletool->IfEdgeSelected[i][j],-1 };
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


