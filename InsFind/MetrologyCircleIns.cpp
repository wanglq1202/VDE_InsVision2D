#include"pch.h"
#include"MetrologyCircleIns.h"



MetrologyCircleIns::MetrologyCircleIns() {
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
	m_dSigmaFitting = 1;
	m_nMaxiterations = 1000;
	m_nIgnorePointsnum = 0;
	m_nFittingType = 1;
	//当前计算卡尺信息
	m_dCenterx_circle_Ins = 10;
	m_dCentery_circle_Ins = 10;
	m_dRadius_circle_Ins = 3;
	m_dAngleStart_circle_Ins = 0;
	m_dAngleEnd_circle_Ins = PI*2;
	//单边缘计分
	m_ScoreFunctions = {};
	m_ScoreFunctions_coffes = {};
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = {};
	m_ScoreFunctionsPair_coffes = {};
	//
	calipersInputins = vector<ccInsSearchRegion>();
}

MetrologyCircleIns::MetrologyCircleIns(ParamNamesFindCircle_Ins ParamNamesFindCircle) {
	//运行参数
	m_nSampleDirection = ParamNamesFindCircle.SampleDirection_circle_Ins;
	m_dMeasureLength1 = ParamNamesFindCircle.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindCircle.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindCircle.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindCircle.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindCircle.EdgePair0Polarity_circle_Ins;
	m_nCalipersNum = ParamNamesFindCircle.CalipersNum_circle_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindCircle.IfEdgePair_circle_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindCircle.EdgePairWidthThreshold_circle_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindCircle.EdgePair0Polarity_circle_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindCircle.EdgePair1Polarity_circle_Ins;
	//拟合参数
	m_dSigmaFitting = ParamNamesFindCircle.SigmaFitting_circle_Ins;
	m_nMaxiterations = ParamNamesFindCircle.Maxiterations_circle_Ins;
	m_nIgnorePointsnum = ParamNamesFindCircle.IgnorePointsnum_circle_Ins;
	m_nFittingType = ParamNamesFindCircle.FittingType;
	//当前计算卡尺信息
	m_dCenterx_circle_Ins = ParamNamesFindCircle.Centerx_circle_Ins;
	m_dCentery_circle_Ins = ParamNamesFindCircle.Centery_circle_Ins;
	m_dRadius_circle_Ins = ParamNamesFindCircle.Radius_circle_Ins;
	m_dAngleStart_circle_Ins = ParamNamesFindCircle.AngleStart_circle_Ins;
	m_dAngleEnd_circle_Ins = ParamNamesFindCircle.AngleEnd_circle_Ins;
	//[打分相关：启动哪个打分函数]
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindCircle.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindCircle.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindCircle.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindCircle.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindCircle.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindCircle.ScoreFunctionsPair_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctionsPair_coffes.push_back(ScoreFunctiontemp);
	}
	//
	calipersInputins = vector<ccInsSearchRegion>();

}




bool MetrologyCircleIns::set_parameters(ParamNamesFindCircle_Ins ParamNamesFindCircle, vector<double> CenterXs, vector<double> CenterYs, vector<double> Degrees,
	vector<double> Width_SearchLengths, vector<double> Height_Projections) {
	//运行参数
	m_nSampleDirection = ParamNamesFindCircle.SampleDirection_circle_Ins;
	m_dMeasureLength1 = ParamNamesFindCircle.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindCircle.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindCircle.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindCircle.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindCircle.EdgePair0Polarity_circle_Ins;
	m_nCalipersNum = ParamNamesFindCircle.CalipersNum_circle_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindCircle.IfEdgePair_circle_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindCircle.EdgePairWidthThreshold_circle_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindCircle.EdgePair0Polarity_circle_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindCircle.EdgePair1Polarity_circle_Ins;
	//拟合参数
	m_dSigmaFitting = ParamNamesFindCircle.SigmaFitting_circle_Ins;
	m_nMaxiterations = ParamNamesFindCircle.Maxiterations_circle_Ins;
	m_nIgnorePointsnum = ParamNamesFindCircle.IgnorePointsnum_circle_Ins;
	m_nFittingType = ParamNamesFindCircle.FittingType;
	//当前计算卡尺信息
	m_dCenterx_circle_Ins = ParamNamesFindCircle.Centerx_circle_Ins;
	m_dCentery_circle_Ins = ParamNamesFindCircle.Centery_circle_Ins;
	m_dRadius_circle_Ins = ParamNamesFindCircle.Radius_circle_Ins;
	m_dAngleStart_circle_Ins = ParamNamesFindCircle.AngleStart_circle_Ins;
	m_dAngleEnd_circle_Ins = ParamNamesFindCircle.AngleEnd_circle_Ins;
	//[打分相关：启动哪个打分函数]
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindCircle.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindCircle.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindCircle.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindCircle.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindCircle.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindCircle.ScoreFunctionsPair_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctionsPair_coffes.push_back(ScoreFunctiontemp);
	}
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



bool MetrologyCircleIns::run(cv::Mat& ImageInput) {

	start = static_cast<double>(cv::getTickCount());


	//【1】传入方式1：调用c#传入的卡尺信息


	int calipersInputinssize = calipersInputins.size();
	this->CaliperResults.resize(calipersInputinssize);
	this->ProjectionFilteredValues.resize(calipersInputinssize);
	this->GradientValues.resize(calipersInputinssize);
	this->EdgePointsAll.resize(calipersInputinssize);
	this->IfEdgeSelected.resize(calipersInputinssize);
	this->ContrastsAll.resize(calipersInputinssize);
	this->PositionsAll.resize(calipersInputinssize);
	this->PositionXsAll.resize(calipersInputinssize);
	this->PositionYsAll.resize(calipersInputinssize);
	this->WidthEdgePair.resize(calipersInputinssize);
	this->EdgePairsAll.resize(calipersInputinssize);
	this->ScoresAll.resize(calipersInputinssize);
	this->EachScoresAll.resize(calipersInputinssize);
	//
	this->startPointsAll.resize(calipersInputinssize);
	this->centerPointsAll.resize(calipersInputinssize);
	//
	//【1】生成各个独立卡尺，并存储每个卡尺的输出信息
//#pragma omp parallel for 
	for (int i = 0; i < calipersInputins.size(); i++) {

		CCalipers_Ins caliperGraphics;
		//
		ccParamNamesCaliper_Ins paramCaliper_Ins;
		paramCaliper_Ins.CaliperCenterx_caliper_Ins = 0;
		paramCaliper_Ins.CaliperCentery_caliper_Ins = 0;
		paramCaliper_Ins.CaliperAngle_caliper_Ins = 0;
		paramCaliper_Ins.Width_SearchLength_caliper_Ins = m_dMeasureLength1;
		paramCaliper_Ins.Height_Projection_caliper_Ins = m_dMeasureLength2;
		paramCaliper_Ins.Sigma_caliper_Ins = m_dSigma;
		paramCaliper_Ins.Threshold_caliper_Ins = m_nThreshold;
		paramCaliper_Ins.IfEdgePair_caliper_Ins = m_nIfEdgePair;
		paramCaliper_Ins.EdgePairWidthThreshold_caliper_Ins = m_nEdgePairWidthThreshold;
		paramCaliper_Ins.EdgePair0Polarity_caliper_Ins = m_nEdgePair0Translation_caliper;
		paramCaliper_Ins.EdgePair1Polarity_caliper_Ins = m_nEdgePair1Translation_caliper;
		paramCaliper_Ins.ScoreFunctions = m_ScoreFunctions;
		paramCaliper_Ins.ScoreFunctionsPair = m_ScoreFunctionsPair;
		paramCaliper_Ins.ScoreFunctions_coffes = m_ScoreFunctions_coffes;
		paramCaliper_Ins.ScoreFunctionsPair_coffes = m_ScoreFunctionsPair_coffes;
		paramCaliper_Ins.MaxPointsnum = 1;
		paramCaliper_Ins.CaliperCenterx_caliper_Ins = calipersInputins[i].CenterX;
		paramCaliper_Ins.CaliperCentery_caliper_Ins = calipersInputins[i].CenterY;
		paramCaliper_Ins.CaliperAngle_caliper_Ins = calipersInputins[i].Angle;
		caliperGraphics.set_parameters_cc(paramCaliper_Ins, calipersInputins[i].CenterX, calipersInputins[i].CenterY,
			calipersInputins[i].Angle, calipersInputins[i].Width_SearchLength, calipersInputins[i].Height_Projection);
		//
		caliperGraphics.run(ImageInput);
		//[1]输出1
		this->CaliperResults[i] = (caliperGraphics.CaliperResult);
		this->ProjectionFilteredValues[i] = (caliperGraphics.ProjectionFilteredValues);
		this->GradientValues[i] = (caliperGraphics.GradientValues);
		//[2]输出2
		this->EdgePointsAll[i] = (caliperGraphics.EdgePointsAll);
		this->IfEdgeSelected[i] = (caliperGraphics.IfEdgeSelected);
		//
		this->startPointsAll[i] = caliperGraphics.m_pdStart;
		this->centerPointsAll[i] = { caliperGraphics.m_nCaliperCenterx,caliperGraphics.m_nCaliperCentery };
		//
		this->ContrastsAll[i] = (caliperGraphics.ContrastsAll);
		this->PositionsAll[i] = (caliperGraphics.PositionsAll);
		this->PositionXsAll[i] = (caliperGraphics.PositionXsAll);
		this->PositionYsAll[i] = (caliperGraphics.PositionYsAll);
		//[3]输出3
		this->EdgePairsAll[i] = (caliperGraphics.EdgePairs);
		this->ScoresAll[i] = (caliperGraphics.ScoresAll);
		this->EachScoresAll[i] = (caliperGraphics.EachScoresAll);

		//[4]输出4
		this->WidthEdgePair[i] = (caliperGraphics.WidthEdgePair);
	}



	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	//【2】开始拟合圆，分为两种情况：单边缘和边缘对
	circleResult.clear();
	IfOnCircleresult.clear();
	vector<vector<cv::Point2d>> EdgePoints;
	//
	if (m_nIfEdgePair == 0) {
		for (int i = 0; i < EdgePointsAll.size(); i++) {
			IfOnCircleresult.push_back(0);
		}
		vector<cv::Point2d> all_EdgePoints;
		//
		for (int i = 0; i < EdgePointsAll.size(); i++) {
			vector<cv::Point2d> temp;
			for (int j = 0; j < IfEdgeSelected[i].size(); j++) {
				if (IfEdgeSelected[i][j] == 1 && this->ScoresAll[i][j] > Accurateness) {
					all_EdgePoints.push_back(EdgePointsAll[i][j]);
					temp.push_back(EdgePointsAll[i][j]);
					break;
				}
				else {
					IfEdgeSelected[i][j] == 0;
				}
			}
			EdgePoints.push_back(temp);
		}
		//
		InsCircle circleresulttemp;
		cv::Point2d pdCenter;
		double dRadius;
		//
		if (this->m_nFittingType == 0) {
			//采用丢失点数拟合
			vector<cv::Point2d> pointsused;
			int flag = caliperGraphicscircle.MissingPointsCircleFilter(all_EdgePoints, circleresulttemp, this->m_nIgnorePointsnum, pointsused);
			if (flag != 0) {
				circleResult.push_back(circleresulttemp);
				//
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() == 0) {
						continue;
					}
					for (cv::Point2d point : pointsused) {
						if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}

		}
		else if (this->m_nFittingType == 1) {
			//采用丢失点数拟合(强制拟合一个圆)
			vector<cv::Point2d> pointsused;
			int flag = caliperGraphicscircle.MissingPointsCircleFilter_ForceSave3Points(all_EdgePoints, circleresulttemp, this->m_nIgnorePointsnum, pointsused);
			if (flag != 0) {
				circleResult.push_back(circleresulttemp);
				//
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() == 0) {
						continue;
					}
					for (cv::Point2d point : pointsused) {
						if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}
		}
		else {
			vector<cv::Point2d> ExcepetEdgePoints;
			int nSize = all_EdgePoints.size() - 1;
			if (nSize >= 0) {
				caliperGraphicscircle.RansacCircleFiler(all_EdgePoints, ExcepetEdgePoints, m_dSigma, m_nMaxiterations);              //sigma,最大迭代次数
				//移出离群点
				for (cv::Point2d point : ExcepetEdgePoints) {
					for (int i = 0; i < nSize + 1; i++) {
						if (point == all_EdgePoints[i]) {
							all_EdgePoints.erase(all_EdgePoints.begin() + i);
							break;
						}
					}
				}
				//判断哪些卡尺的点参与了拟合
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() > 0) {
						//判断当前点在不在all_EdgePoints内，如果在IfOnLineresult[i]赋1
						for (cv::Point2d point : all_EdgePoints) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnCircleresult[i] = 1;
							}
						}
					}
				}
				//
				nSize = all_EdgePoints.size() - 1;
				//
				int flag = caliperGraphicscircle.FitCircleWithLeastSquare(all_EdgePoints, pdCenter, dRadius);
				if (dRadius >= 0) {
					circleresulttemp = InsCircle(pdCenter, dRadius);
					circleResult.push_back(circleresulttemp);
				}
			}

		}

		//return true;
	}
	else {
		for (int i = 0; i < EdgePairsAll.size(); i++) {
			IfOnCircleresult.push_back(0);
		}
		//
		vector<cv::Point2d> all_EdgePoints;
		for (int i = 0; i < EdgePairsAll.size(); i++) {
			vector<cv::Point2d> temp;
			for (int j = 0; j < IfEdgeSelected[i].size(); j++) {
				if (IfEdgeSelected[i][j] == 1) {
					all_EdgePoints.push_back(EdgePairsAll[i][j].center);
					temp.push_back(EdgePairsAll[i][j].center);
					break;
				}
			}
			EdgePoints.push_back(temp);
		}
		//
		InsCircle circleresulttemp;
		cv::Point2d pdCenter;
		double dRadius;
		//
		if (this->m_nFittingType == 0) {
			//采用丢失点数拟合
			vector<cv::Point2d> pointsused;
			int flag = caliperGraphicscircle.MissingPointsCircleFilter(all_EdgePoints, circleresulttemp, this->m_nIgnorePointsnum, pointsused);
			if (flag != 0) {
				circleResult.push_back(circleresulttemp);
				//
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() == 0) {
						continue;
					}
					for (cv::Point2d point : pointsused) {
						if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}

		}
		else if (this->m_nFittingType == 1) {
			//采用丢失点数拟合(强制拟合一个圆)
			vector<cv::Point2d> pointsused;
			int flag = caliperGraphicscircle.MissingPointsCircleFilter_ForceSave3Points(all_EdgePoints, circleresulttemp, this->m_nIgnorePointsnum, pointsused);
			if (flag != 0) {
				circleResult.push_back(circleresulttemp);
				//
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() == 0) {
						continue;
					}
					for (cv::Point2d point : pointsused) {
						if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
							IfOnCircleresult[i] = 1;
						}
					}
				}
			}
		}
		else {
			vector<cv::Point2d> ExcepetEdgePoints;
			int nSize = all_EdgePoints.size() - 1;
			if (nSize >= 0) {
				caliperGraphicscircle.RansacCircleFiler(all_EdgePoints, ExcepetEdgePoints, m_dSigma, m_nMaxiterations);              //sigma,最大迭代次数
				//移出离群点
				for (cv::Point2d point : ExcepetEdgePoints) {
					for (int i = 0; i < nSize + 1; i++) {
						if (point == all_EdgePoints[i]) {
							all_EdgePoints.erase(all_EdgePoints.begin() + i);
							break;
						}
					}
				}
				//判断哪些卡尺的点参与了拟合
				for (int i = 0; i < EdgePoints.size(); i++) {
					if (EdgePoints[i].size() > 0) {
						//判断当前点在不在all_EdgePoints内，如果在IfOnLineresult[i]赋1
						for (cv::Point2d point : all_EdgePoints) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnCircleresult[i] = 1;
							}
						}
					}
				}
				//
				nSize = all_EdgePoints.size() - 1;
				//
				int flag = caliperGraphicscircle.FitCircleWithLeastSquare(all_EdgePoints, pdCenter, dRadius);
				if (dRadius >= 0) {
					circleresulttemp = InsCircle(pdCenter, dRadius);
					circleResult.push_back(circleresulttemp);
				}
			}

		}
	}





	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());





	//【3】开始计算拟合误差
	Distances.clear();
	RMS = 0;
	if (circleResult.size() > 0) {
		for (int i = 0; i < EdgePoints.size(); i++) {
			if (m_nIfEdgePair == 0) {
				if (EdgePoints[i].size() > 0) {
					double temp;
					Distances.push_back(abs(insmathobject.DistancePointCircle(EdgePoints[i][0].x, EdgePoints[i][0].y, circleResult[0], temp, temp)));
				}
				else {
					Distances.push_back(-1);
				}
			}
			else {
				if (EdgePoints[i].size() > 0) {
					double temp;
					Distances.push_back(abs(insmathobject.DistancePointCircle(EdgePoints[i][0].x,EdgePoints[i][0].y, circleResult[0], temp, temp)));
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



	//delete[] c_ScoreFunctions;
	//delete[] c_ScoreFunctionsPair;



	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	return true;
}




bool MetrologyCircleIns::run(cv::Mat& ImageInput, cv::Point2d center, double radius, double angleStart, double angleEnd) {
	//【1】计算卡尺位置信息
	caliperGraphicscircle.CreateCaliper(ImageInput, center, radius, angleStart,  angleEnd, m_dMeasureLength1, m_dMeasureLength2,
		m_dSigma, m_nThreshold, m_nPolarity, m_nCalipersNum,m_nSampleDirection);
	calipersInputins.clear();
	for (int i = 0; i < caliperGraphicscircle.Calipers.size(); i++) {
		ccInsSearchRegion sr;
		sr.CenterX = caliperGraphicscircle.Calipers[i].center.x;
		sr.CenterY = caliperGraphicscircle.Calipers[i].center.y;
		sr.Angle = caliperGraphicscircle.Calipers[i].angle;
		sr.Width_SearchLength = m_dMeasureLength1;
		sr.Height_Projection = m_dMeasureLength2;
		calipersInputins.push_back(sr);
	}
	//【2】
	return this->run(ImageInput);
}