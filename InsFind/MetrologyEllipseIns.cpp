#include"pch.h"
#include"MetrologyEllipseIns.h"



MetrologyEllipseIns::MetrologyEllipseIns() {
	//运行参数
	m_nSampleDirection = 0;
	m_dMeasureLength1 = 20;
	m_dMeasureLength2 = 10;
	m_dSigma = 1;
	m_nThreshold = 10;
	m_nPolarity = 0;
	m_nCalipersNum = 5;
	//边缘对参数
	m_nIfEdgePair = 0;
	m_nEdgePairWidthThreshold = 10;
	m_nEdgePair0Translation_caliper = 0;
	m_nEdgePair1Translation_caliper = 0;
	//拟合参数
	m_dThresholdFitting = 5;
	m_nMaxiterations = 1000;
	m_nIgnorePointsnum = 0;
	m_nFittingType = 0;
	//当前计算卡尺信息
	m_dCenterx_ellipse_Ins = 10;
	m_dCentery_ellipse_Ins = 10;
	m_dRadiusL_ellipse_Ins = 3;
	m_dRadiusS_ellipse_Ins = 2;
	m_dAngle_ellipse_Ins = 0;
	m_dAngleStart_ellipse_Ins = 0;
	m_dAngleEnd_ellipse_Ins = PI*2;
	//单边缘计分
	m_ScoreFunctions = {};
	m_ScoreFunctions_coffes = {};
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = {};
	m_ScoreFunctionsPair_coffes = {};
	//
	calipersInputins = vector<ccInsSearchRegion>();
	//
	caliperGraphicsellipse.m_nMaxiterations = m_nMaxiterations;
	caliperGraphicsellipse.m_dthresholdFitting = m_dThresholdFitting;

}

MetrologyEllipseIns::MetrologyEllipseIns(ParamNamesFindEllipse_Ins ParamNamesFindEllipse) {
	//运行参数
	m_nSampleDirection = ParamNamesFindEllipse.SampleDirection_ellipse_Ins;
	m_dMeasureLength1 = ParamNamesFindEllipse.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindEllipse.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindEllipse.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindEllipse.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindEllipse.EdgePair0Polarity_ellipse_Ins;
	m_nCalipersNum = ParamNamesFindEllipse.CalipersNum_ellipse_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindEllipse.IfEdgePair_ellipse_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindEllipse.EdgePairWidthThreshold_ellipse_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindEllipse.EdgePair0Polarity_ellipse_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindEllipse.EdgePair1Polarity_ellipse_Ins;
	//拟合参数
	m_dThresholdFitting = ParamNamesFindEllipse.ThresholdFitting_ellipse_Ins;
	m_nMaxiterations = ParamNamesFindEllipse.Maxiterations_ellipse_Ins;
	m_nIgnorePointsnum = ParamNamesFindEllipse.IgnorePointsnum_ellipse_Ins;
	m_nFittingType = ParamNamesFindEllipse.FittingType;
	//当前计算卡尺信息
	m_dCenterx_ellipse_Ins = ParamNamesFindEllipse.Centerx_ellipse_Ins;
	m_dCentery_ellipse_Ins = ParamNamesFindEllipse.Centery_ellipse_Ins;
	m_dRadiusL_ellipse_Ins = ParamNamesFindEllipse.RadiusL_ellipse_Ins;
	m_dRadiusS_ellipse_Ins = ParamNamesFindEllipse.RadiusS_ellipse_Ins;
	m_dAngle_ellipse_Ins = ParamNamesFindEllipse.Angle_ellipse_Ins;
	m_dAngleStart_ellipse_Ins = ParamNamesFindEllipse.AngleStart_ellipse_Ins;
	m_dAngleEnd_ellipse_Ins = ParamNamesFindEllipse.AngleEnd_ellipse_Ins;
	//[打分相关：启动哪个打分函数]
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindEllipse.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindEllipse.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindEllipse.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindEllipse.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindEllipse.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindEllipse.ScoreFunctionsPair_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctionsPair_coffes.push_back(ScoreFunctiontemp);
	}
	//
	calipersInputins = vector<ccInsSearchRegion>();
	//
	caliperGraphicsellipse.m_nMaxiterations = m_nMaxiterations;
	caliperGraphicsellipse.m_dthresholdFitting = m_dThresholdFitting;
}




bool MetrologyEllipseIns::set_parameters(ParamNamesFindEllipse_Ins ParamNamesFindEllipse, vector<double> CenterXs,
	vector<double> CenterYs, vector<double> Degrees,vector<double> Width_SearchLengths, vector<double> Height_Projections) {
	//运行参数
	m_nSampleDirection = ParamNamesFindEllipse.SampleDirection_ellipse_Ins;
	m_dMeasureLength1 = ParamNamesFindEllipse.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindEllipse.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindEllipse.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindEllipse.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindEllipse.EdgePair0Polarity_ellipse_Ins;
	m_nCalipersNum = ParamNamesFindEllipse.CalipersNum_ellipse_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindEllipse.IfEdgePair_ellipse_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindEllipse.EdgePairWidthThreshold_ellipse_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindEllipse.EdgePair0Polarity_ellipse_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindEllipse.EdgePair1Polarity_ellipse_Ins;
	//拟合参数
	m_dThresholdFitting = ParamNamesFindEllipse.ThresholdFitting_ellipse_Ins;
	m_nMaxiterations = ParamNamesFindEllipse.Maxiterations_ellipse_Ins;
	m_nIgnorePointsnum = ParamNamesFindEllipse.IgnorePointsnum_ellipse_Ins;
	m_nFittingType = ParamNamesFindEllipse.FittingType;
	//当前计算卡尺信息
	m_dCenterx_ellipse_Ins = ParamNamesFindEllipse.Centerx_ellipse_Ins;
	m_dCentery_ellipse_Ins = ParamNamesFindEllipse.Centery_ellipse_Ins;
	m_dRadiusL_ellipse_Ins = ParamNamesFindEllipse.RadiusL_ellipse_Ins;
	m_dRadiusS_ellipse_Ins = ParamNamesFindEllipse.RadiusS_ellipse_Ins;
	m_dAngle_ellipse_Ins = ParamNamesFindEllipse.Angle_ellipse_Ins;
	m_dAngleStart_ellipse_Ins = ParamNamesFindEllipse.AngleStart_ellipse_Ins;
	m_dAngleEnd_ellipse_Ins = ParamNamesFindEllipse.AngleEnd_ellipse_Ins;
	//[打分相关：启动哪个打分函数]
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindEllipse.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindEllipse.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindEllipse.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindEllipse.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindEllipse.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindEllipse.ScoreFunctionsPair_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctionsPair_coffes.push_back(ScoreFunctiontemp);
	}
	//
	caliperGraphicsellipse.m_nMaxiterations = m_nMaxiterations;
	caliperGraphicsellipse.m_dthresholdFitting = m_dThresholdFitting;
	//
	calipersInputins.clear();
	for (int i = 0; i < CenterXs.size(); i++) {
		ccInsSearchRegion sr;
		sr.CenterX = CenterXs[i];
		sr.CenterY = CenterYs[i];
		sr.Angle = Degrees[i];
		sr.Height_Projection = Height_Projections[i];
		sr.Width_SearchLength = Width_SearchLengths[i];
		calipersInputins.push_back(sr);
	}
	return true;
}



// 计算点到椭圆的最小距离
#define MaxDouble 1.79769e+308 
#define MinDouble 2.22507e-308




bool MetrologyEllipseIns::run(cv::Mat& ImageInput) {
	//【1】传入方式1：调用c#传入的卡尺信息
	ParamNamesCaliper_Ins paramCaliper_Ins;
	paramCaliper_Ins.CaliperCenterx_caliper_Ins = 0;
	paramCaliper_Ins.CaliperCentery_caliper_Ins = 0;
	paramCaliper_Ins.CaliperAngle_caliper_Ins = 0;
	//
	paramCaliper_Ins.Width_SearchLength_caliper_Ins = m_dMeasureLength1;
	paramCaliper_Ins.Height_Projection_caliper_Ins = m_dMeasureLength2;
	paramCaliper_Ins.Sigma_caliper_Ins = m_dSigma;
	paramCaliper_Ins.Threshold_caliper_Ins = m_nThreshold;
	//
	paramCaliper_Ins.IfEdgePair_caliper_Ins = m_nIfEdgePair;
	paramCaliper_Ins.EdgePairWidthThreshold_caliper_Ins = m_nEdgePairWidthThreshold;
	paramCaliper_Ins.EdgePair0Polarity_caliper_Ins = m_nEdgePair0Translation_caliper;
	paramCaliper_Ins.EdgePair1Polarity_caliper_Ins = m_nEdgePair1Translation_caliper;
	//
	int* c_ScoreFunctions = new int[m_ScoreFunctions.size()];
	for (int i = 0; i < m_ScoreFunctions.size(); i++) {
		c_ScoreFunctions[i] = m_ScoreFunctions[i];
	}
	int* c_ScoreFunctionsPair = new int[m_ScoreFunctionsPair.size()];
	for (int i = 0; i < m_ScoreFunctionsPair.size(); i++) {
		c_ScoreFunctionsPair[i] = m_ScoreFunctionsPair[i];
	}
	paramCaliper_Ins.ScoreFunctions = c_ScoreFunctions;
	paramCaliper_Ins.ScoreFunctionsNum = m_ScoreFunctions.size();
	paramCaliper_Ins.ScoreFunctionsPair = c_ScoreFunctionsPair;
	paramCaliper_Ins.ScoreFunctionsPairNum = m_ScoreFunctionsPair.size();
	//
	paramCaliper_Ins.MaxPointsnum = 1;
	//

	this->CaliperResults.clear();
	this->ProjectionFilteredValues.clear();
	this->GradientValues.clear();
	//
	this->EdgePointsAll.clear();
	this->IfEdgeSelected.clear();
	this->ContrastsAll.clear();
	this->PositionsAll.clear();
	this->PositionXsAll.clear();
	this->PositionYsAll.clear();
	//
	this->WidthEdgePair.clear();
	//[4]2023.06.07计分
	////单边缘计分
	//this->ScoresConstrastAll.clear();
	//this->ScoresPositionAll.clear();
	//this->ScoresPositionNegAll.clear();
	//this->ScoresPositionPosiAll.clear();
	////边缘对相关（预留接口）
	//this->ScoresPositionPairAll.clear();
	//this->ScoresPositionPairNegAll.clear();
	//this->ScoresPositionPairPosiAll.clear();
	//this->ScoresSizeDiffPairAll.clear();
	//this->ScoresSizePairAll.clear();
	//
	this->ScoresAll.clear();
	this->EachScoresAll.clear();

	//
	//
	//【1】生成各个独立卡尺，并存储每个卡尺的输出信息
	for (int i = 0; i < calipersInputins.size(); i++) {

		paramCaliper_Ins.CaliperCenterx_caliper_Ins = calipersInputins[i].CenterX;
		paramCaliper_Ins.CaliperCentery_caliper_Ins = calipersInputins[i].CenterY;
		paramCaliper_Ins.CaliperAngle_caliper_Ins = calipersInputins[i].Angle;
		//
		caliperGraphics.set_parameters(paramCaliper_Ins, calipersInputins[i].CenterX, calipersInputins[i].CenterY,
			calipersInputins[i].Angle, calipersInputins[i].Width_SearchLength, calipersInputins[i].Height_Projection);
		caliperGraphics.run(ImageInput);
		//[1]输出1
		this->CaliperResults.push_back(caliperGraphics.CaliperResult);
		this->ProjectionFilteredValues.push_back(caliperGraphics.ProjectionFilteredValues);
		this->GradientValues.push_back(caliperGraphics.GradientValues);
		//[3]输出3
		this->EdgePointsAll.push_back(caliperGraphics.EdgePointsAll);
		this->IfEdgeSelected.push_back(caliperGraphics.IfEdgeSelected);
		//
		this->ContrastsAll.push_back(caliperGraphics.ContrastsAll);
		this->PositionsAll.push_back(caliperGraphics.PositionsAll);
		this->PositionXsAll.push_back(caliperGraphics.PositionXsAll);
		this->PositionYsAll.push_back(caliperGraphics.PositionYsAll);
		//2023.06.07计分
		//单边缘计分
		//this->ScoresConstrastAll.push_back(caliperGraphics.ScoresConstrastAll);
		//this->ScoresPositionAll.push_back(caliperGraphics.ScoresPositionAll);
		//this->ScoresPositionNegAll.push_back(caliperGraphics.ScoresPositionNegAll);
		//this->ScoresPositionPosiAll.push_back(caliperGraphics.ScoresPositionPosiAll);
		//边缘对相关（预留接口）
		//this->ScoresPositionPairAll.push_back(caliperGraphics.ScoresPositionPairAll);
		//this->ScoresPositionPairNegAll.push_back(caliperGraphics.ScoresPositionPairNegAll);
		//this->ScoresPositionPairPosiAll.push_back(caliperGraphics.ScoresPositionPairPosiAll);
		//this->ScoresSizeDiffPairAll.push_back(caliperGraphics.ScoresSizeDiffPairAll);
		//this->ScoresSizePairAll.push_back(caliperGraphics.ScoresSizePairAll);
		//
		this->ScoresAll.push_back(caliperGraphics.ScoresAll);
		this->EachScoresAll.push_back(caliperGraphics.EachScoresAll);
		//[4]输出4
		this->WidthEdgePair.push_back(caliperGraphics.WidthEdgePair);
	}
	//【2】开始拟合圆，分为两种情况：单边缘和边缘对
	ellipseResult.clear();
	IfOnEllipseresult.clear();
	vector<vector<cv::Point2d>> EdgePoints;
	//
	for (int i = 0; i < EdgePointsAll.size(); i++) {
		IfOnEllipseresult.push_back(0);
	}
	if (m_nIfEdgePair == 0) {
		vector<cv::Point2d> all_EdgePoints;
		for (int i = 0; i < EdgePoints.size(); i++) {
			vector<cv::Point2d> temp;
			for (int j = 0; j < IfEdgeSelected[i].size(); j++) {
				if (IfEdgeSelected[i][j] == 1) {
					all_EdgePoints.push_back(EdgePointsAll[i][j]);
					temp.push_back(EdgePointsAll[i][j]);
					break;
				}
			}
			EdgePoints.push_back(temp);
		}
		vector<cv::Point2d> WithinPoints;
		//
		int nSize = all_EdgePoints.size() - 1;
		if (nSize >= 5) {
			//开始执行拟合
			if (this->m_nFittingType == 0) {
				vector<cv::Point2d> pointsused;
				InsEllipse ellipsetemp;
				int flag = caliperGraphicsellipse.MissingPointsEllipseFilter(all_EdgePoints, ellipsetemp,this->m_nIgnorePointsnum, pointsused);
				if (flag!=0) {
					ellipseResult.push_back(ellipsetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnEllipseresult[i] = 1;
							}
						}
					}
				}
			}
			else if (this->m_nFittingType == 1) {
				vector<cv::Point2d> pointsused;
				InsEllipse ellipsetemp;
				int flag = caliperGraphicsellipse.MissingPointsEllipseFilter_ForceSave5Points(all_EdgePoints, ellipsetemp, this->m_nIgnorePointsnum, pointsused);
				if (flag != 0) {
					ellipseResult.push_back(ellipsetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnEllipseresult[i] = 1;
							}
						}
					}
				}
			}
			else{
				caliperGraphicsellipse.EllipseRansacFilter(all_EdgePoints, WithinPoints);              //sigma,最大迭代次数
			   //判断哪些卡尺的点参与了拟合
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() > 0) {
						//判断当前点在不在all_EdgePoints内，如果在IfOnLineresult[i]赋1
						for (cv::Point2d point : WithinPoints) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnEllipseresult[i] = 1;
							}
						}
					}
				}
				//
				nSize = all_EdgePoints.size() - 1;
				//
				cv::RotatedRect ellipserect;
				caliperGraphicsellipse.FitEllipse(WithinPoints, ellipserect);
				InsEllipse ellipseresulttemp(byCVRotatedRect(ellipserect));
				if (ellipseresulttemp.RadiusL>0 && ellipseresulttemp.RadiusS > 0) {
					ellipseResult.push_back(ellipseresulttemp);
				}
			}
		}
		//return true;
	}
	//【3】开始计算拟合误差
	Distances.clear();
	RMS = 0;
	if (ellipseResult.size() > 0) {
		for (int i = 0; i < EdgePoints.size(); i++) {
			if (m_nIfEdgePair == 0) {
				if (EdgePoints[i].size() > 0) {
					double temp;
					Distances.push_back(insmathobject.DistancePointEllipse(EdgePoints[i][0].x, EdgePoints[i][0].y, ellipseResult[0], temp,temp));
				}
				else {
					Distances.push_back(-1);
				}
			}
			else {
				if (EdgePoints[i].size() > 0) {
					double temp;
					Distances.push_back(insmathobject.DistancePointEllipse((EdgePoints[i][0].x + EdgePoints[i][1].x) / 2, (EdgePoints[i][0].y + EdgePoints[i][1].y) / 2, ellipseResult[0],  temp,temp));
				}
				else {
					Distances.push_back(-1);
				}
			}
		}
	}
	else {
		for (int i = 0; i < EdgePoints.size(); i++) {
			Distances.push_back(-1);
		}
	}
	//
	double RMSPOW = 0;
	double RMSNum = 0;
	for (int i = 0; i < Distances.size(); i++) {
		if (Distances[i] > -0.5) {
			RMSNum++;
			RMSPOW += Distances[i] * Distances[i];
		}
	}
	RMS = sqrt(RMSPOW / RMSNum);


	delete[] c_ScoreFunctions;
	delete[] c_ScoreFunctionsPair;
	return true;
}




bool MetrologyEllipseIns::run(cv::Mat& ImageInput,cv::Point2d center, double radiusL, double radiusS, double angle, double angleStart, double angleEnd) {
	//【1】计算卡尺位置信息
	//cv::RotatedRect ellepseInit;
	//ellepseInit.center = center;
	//ellepseInit.size.width = radiusL * 2;
	//ellepseInit.size.height = radiusS * 2;
	//ellepseInit.angle = angle;


	InsRectangleAffine ellepseInit(center, radiusL * 2, radiusS * 2, angle);


	caliperGraphicsellipse.CreateCaliper(ImageInput, ellepseInit, angleStart, angleEnd, m_dMeasureLength1, m_dMeasureLength2,
		m_dSigma, m_nThreshold, m_nPolarity, m_nCalipersNum, m_nSampleDirection);
	calipersInputins.clear();
	for (int i = 0; i < caliperGraphicsellipse.Calipers.size(); i++) {
		ccInsSearchRegion sr;
		sr.CenterX = caliperGraphicsellipse.Calipers[i].center.x;
		sr.CenterY = caliperGraphicsellipse.Calipers[i].center.y;
		sr.Angle = caliperGraphicsellipse.Calipers[i].angle;
		sr.Width_SearchLength = m_dMeasureLength1;
		sr.Height_Projection = m_dMeasureLength2;
		calipersInputins.push_back(sr);
	}
	//【2】
	return this->run(ImageInput);
}