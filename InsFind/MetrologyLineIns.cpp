#include"pch.h"
#include"MetrologyLineIns.h"



MetrologyLineIns::MetrologyLineIns() {
	//运行参数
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
	m_dStartx_line_Ins = 0;
	m_dStarty_line_Ins = 0;
	m_dEndx_line_Ins = 0;
	m_dEndy_line_Ins = 0;
	m_dMeasureAngle_line_Ins = PI/2;
	//
	//单边缘计分
	m_ScoreFunctions = {};
	m_ScoreFunctions_coffes = {};
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = {};
	m_ScoreFunctionsPair_coffes = {};
	//
	calipersInputins = vector<ccInsSearchRegion>();
}




MetrologyLineIns::MetrologyLineIns(ParamNamesFindLine_Ins ParamNamesFindLine) {
	//运行参数
	m_dMeasureLength1 = ParamNamesFindLine.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindLine.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindLine.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindLine.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nCalipersNum = ParamNamesFindLine.CalipersNum_line_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindLine.IfEdgePair_line_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindLine.EdgePairWidthThreshold_line_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindLine.EdgePair1Polarity_line_Ins;
	//拟合参数
	m_dSigmaFitting = ParamNamesFindLine.SigmaFitting_line_Ins;
	m_nMaxiterations = ParamNamesFindLine.Maxiterations_line_Ins;
	m_nIgnorePointsnum = ParamNamesFindLine.IgnorePointsnum_line_Ins;
	m_nFittingType = ParamNamesFindLine.FittingType;
	//当前计算卡尺信息
	m_dStartx_line_Ins = ParamNamesFindLine.Startx_line_Ins;
	m_dStarty_line_Ins = ParamNamesFindLine.Starty_line_Ins;
	m_dEndx_line_Ins = ParamNamesFindLine.Endx_line_Ins;
	m_dEndy_line_Ins = ParamNamesFindLine.Endy_line_Ins;
	m_dMeasureAngle_line_Ins = ParamNamesFindLine.MeasureAngle_line_Ins;
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindLine.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindLine.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindLine.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindLine.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindLine.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindLine.ScoreFunctionsPair_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctionsPair_coffes.push_back(ScoreFunctiontemp);
	}
	//
	calipersInputins = vector<ccInsSearchRegion>();

}




bool MetrologyLineIns::set_parameters(ParamNamesFindLine_Ins ParamNamesFindLine, vector<double> CenterXs, vector<double> CenterYs, vector<double> Angles,
	vector<double> Width_SearchLengths, vector<double> Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesFindLine.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindLine.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindLine.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindLine.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nCalipersNum = ParamNamesFindLine.CalipersNum_line_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindLine.IfEdgePair_line_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindLine.EdgePairWidthThreshold_line_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindLine.EdgePair1Polarity_line_Ins;
	//拟合参数
	m_dSigmaFitting = ParamNamesFindLine.SigmaFitting_line_Ins;
	m_nMaxiterations = ParamNamesFindLine.Maxiterations_line_Ins;
	m_nIgnorePointsnum = ParamNamesFindLine.IgnorePointsnum_line_Ins;
	m_nFittingType = ParamNamesFindLine.FittingType;
	//当前计算卡尺信息
	m_dStartx_line_Ins = ParamNamesFindLine.Startx_line_Ins;
	m_dStarty_line_Ins = ParamNamesFindLine.Starty_line_Ins;
	m_dEndx_line_Ins = ParamNamesFindLine.Endx_line_Ins;
	m_dEndy_line_Ins = ParamNamesFindLine.Endy_line_Ins;
	m_dMeasureAngle_line_Ins = ParamNamesFindLine.MeasureAngle_line_Ins;
	//[打分相关：启动哪个打分函数]
//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	m_ScoreFunctions_coffes.clear();
	int index_sf = 0;
	for (int i = 0; i < ParamNamesFindLine.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesFindLine.ScoreFunctions[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindLine.ScoreFunctions_coffes[index_sf]);
			index_sf++;
		}
		m_ScoreFunctions_coffes.push_back(ScoreFunctiontemp);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	m_ScoreFunctionsPair_coffes.clear();
	index_sf = 0;
	for (int i = 0; i < ParamNamesFindLine.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesFindLine.ScoreFunctionsPair[i]);
		//
		vector<float> ScoreFunctiontemp;
		for (int j = 0; j < 6; j++) {
			ScoreFunctiontemp.push_back(ParamNamesFindLine.ScoreFunctionsPair_coffes[index_sf]);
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
		sr.Angle = Angles[i];
		sr.Height_Projection = Height_Projections[i];
		sr.Width_SearchLength = Width_SearchLengths[i];
		calipersInputins.push_back(sr);
	}
	return true;
}







bool MetrologyLineIns::set_parameters(ccParamNamesFindLine_Ins ParamNamesFindLine, vector<double> CenterXs, vector<double> CenterYs, vector<double> Angles,
	vector<double> Width_SearchLengths, vector<double> Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesFindLine.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesFindLine.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesFindLine.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesFindLine.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nCalipersNum = ParamNamesFindLine.CalipersNum_line_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesFindLine.IfEdgePair_line_Ins;
	m_nEdgePairWidthThreshold = ParamNamesFindLine.EdgePairWidthThreshold_line_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesFindLine.EdgePair0Polarity_line_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesFindLine.EdgePair1Polarity_line_Ins;
	//拟合参数
	m_dSigmaFitting = ParamNamesFindLine.SigmaFitting_line_Ins;
	m_nMaxiterations = ParamNamesFindLine.Maxiterations_line_Ins;
	m_nIgnorePointsnum = ParamNamesFindLine.IgnorePointsnum_line_Ins;
	m_nFittingType = ParamNamesFindLine.FittingType;
	//当前计算卡尺信息
	m_dStartx_line_Ins = ParamNamesFindLine.Startx_line_Ins;
	m_dStarty_line_Ins = ParamNamesFindLine.Starty_line_Ins;
	m_dEndx_line_Ins = ParamNamesFindLine.Endx_line_Ins;
	m_dEndy_line_Ins = ParamNamesFindLine.Endy_line_Ins;
	m_dMeasureAngle_line_Ins = ParamNamesFindLine.MeasureAngle_line_Ins;
	//[打分相关：启动哪个打分函数]0
	//单边缘计分
	m_ScoreFunctions = ParamNamesFindLine.ScoreFunctions;
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = ParamNamesFindLine.ScoreFunctionsPair;
	//
	calipersInputins.clear();
	for (int i = 0; i < CenterXs.size(); i++) {
		ccInsSearchRegion sr;
		sr.CenterX = CenterXs[i];
		sr.CenterY = CenterYs[i];
		sr.Angle = Angles[i];
		sr.Height_Projection = Height_Projections[i];
		sr.Width_SearchLength = Width_SearchLengths[i];
		calipersInputins.push_back(sr);
	}
	return true;
}






bool MetrologyLineIns::run(cv::Mat& ImageInput) {

	//【1】传入方式1：调用c#传入的卡尺信息
	
	//
	double m_dAngle = GetAngleVecWithX(cv::Point2d(m_dStartx_line_Ins, m_dStarty_line_Ins), cv::Point2d(m_dEndx_line_Ins, m_dEndy_line_Ins));
	//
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
		//
		//[1]输出1
		this->CaliperResults[i] = (caliperGraphics.CaliperResult);
		this->ProjectionFilteredValues[i] = (caliperGraphics.ProjectionFilteredValues);
		this->GradientValues[i] = (caliperGraphics.GradientValues);
		//[2]输出2
		this->EdgePointsAll[i] = (caliperGraphics.EdgePointsAll);
		this->IfEdgeSelected[i] = (caliperGraphics.IfEdgeSelected);
		//
		this->ContrastsAll[i] = (caliperGraphics.ContrastsAll);
		this->PositionsAll[i] = (caliperGraphics.PositionsAll);
		this->PositionXsAll[i] = (caliperGraphics.PositionXsAll);
		this->PositionYsAll[i] = (caliperGraphics.PositionYsAll);
		//
		this->startPointsAll[i] = caliperGraphics.m_pdStart;
		this->centerPointsAll[i] = { caliperGraphics .m_nCaliperCenterx,caliperGraphics.m_nCaliperCentery};
		//[3]输出3
		this->EdgePairsAll[i] = (caliperGraphics.EdgePairs);
		this->ScoresAll[i] = (caliperGraphics.ScoresAll);
		this->EachScoresAll[i] = (caliperGraphics.EachScoresAll);

		//[4]输出4
		this->WidthEdgePair[i] = (caliperGraphics.WidthEdgePair);
	}



	//【2】开始拟合直线，分为两种情况：单边缘和边缘对
	lineResult.clear();
	IfOnLineresult.clear();
	//
	vector<vector<cv::Point2d>> EdgePoints;
    //
	if (m_nIfEdgePair == 0) {
		for (int i = 0; i < EdgePointsAll.size(); i++) {
			IfOnLineresult.push_back(0);
		}
		//
		vector<cv::Point2d> all_EdgePoints;
		for (int i = 0; i < EdgePointsAll.size(); i++) {
			vector<cv::Point2d> temp;
			for (int j = 0; j < IfEdgeSelected[i].size(); j++) {
				if (IfEdgeSelected[i][j] == 1 && this->ScoresAll[i][j]>Accurateness) {
					all_EdgePoints.push_back(EdgePointsAll[i][j]);
					temp.push_back(EdgePointsAll[i][j]);
					break;
				}
				else {
					IfEdgeSelected[i][j] = 0;
				}
			}
			EdgePoints.push_back(temp);
		}
		vector<cv::Point2d> ExcepetEdgePoints;
		//
		cv::Vec4f lines;
		int nSize = all_EdgePoints.size() - 1;
		cv::Point2d pdStart = cv::Point2d(-1, -1);
		cv::Point2d pdEnd = cv::Point2d(-1, -1);
		double dAngle = 0;
		if (nSize >= 1) {
			if (this->m_nFittingType == 0) {
				//默认采用丢失点数拟合
				vector<cv::Point2d> pointsused;
				InsLine linetemp;
				int flag = caliperGraphicsline.MissingPointsLineFilter(all_EdgePoints, linetemp, this->m_nIgnorePointsnum, pointsused);
				if (flag != 0) {
					lineResult.push_back(linetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
			}
			else if (this->m_nFittingType == 1) {
				vector<cv::Point2d> pointsused;
				InsLine linetemp;
				int flag = caliperGraphicsline.MissingPointsLineFilter_ForceSave2Points(all_EdgePoints, linetemp, this->m_nIgnorePointsnum, pointsused);
				if (flag != 0) {
					lineResult.push_back(linetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
			}
			else {
				caliperGraphicsline.RansacLineFiler(all_EdgePoints, ExcepetEdgePoints, m_dSigma, m_nMaxiterations);              //sigma,最大迭代次数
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
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
				//
				nSize = all_EdgePoints.size() - 1;
				//
				cv::fitLine(all_EdgePoints, lines, cv::DIST_L2, 0, 0.01, 0.01);                      // 距离类型,距离参数,径向的精度参数,角度精度参数
				double dK = lines[1] / lines[0];
				double dB = lines[3] - dK * lines[2];
				//
				cv::Point2d pdfitLineP1 = cv::Point2d(all_EdgePoints[0].x, dK * (all_EdgePoints[0].x - lines[2]) + lines[3]);
				cv::Point2d pdfitLineP2 = cv::Point2d(all_EdgePoints[nSize].x, dK * (all_EdgePoints[nSize].x - lines[2]) + lines[3]);
				cv::Point2d pdP11(0, 0), pdP22(0, 0);
				//计算拟合线与沿测量角方向经过边缘点的直线的交点。
				GetEndPointsOfLine(all_EdgePoints[0], m_dAngle - PI / 2, m_dMeasureLength1, pdP11, pdP22);
				pdStart = GetIntersectionOfLines(pdfitLineP1, pdfitLineP2, pdP11, pdP22);
				GetEndPointsOfLine(all_EdgePoints[nSize], m_dAngle - PI / 2, m_dMeasureLength1, pdP11, pdP22);
				pdEnd = GetIntersectionOfLines(pdfitLineP1, pdfitLineP2, pdP11, pdP22);
				dAngle = GetAngleVecWithX(pdStart, pdEnd);
				//
				InsLine lineresulttemp(cv::Point2f(pdStart), dAngle);
				lineResult.push_back(lineresulttemp);
			}

		}
	}
	else {
		for (int i = 0; i < EdgePairsAll.size(); i++) {
			IfOnLineresult.push_back(0);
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
		vector<cv::Point2d> ExcepetEdgePoints;
		//
		cv::Vec4f lines;
		int nSize = all_EdgePoints.size() - 1;
		cv::Point2d pdStart = cv::Point2d(-1, -1);
		cv::Point2d pdEnd = cv::Point2d(-1, -1);
		double dAngle = 0;
		if (nSize >= 1) {
			if (this->m_nFittingType == 0) {
				//默认采用丢失点数拟合
				vector<cv::Point2d> pointsused;
				InsLine linetemp;
				int flag = caliperGraphicsline.MissingPointsLineFilter(all_EdgePoints, linetemp, this->m_nIgnorePointsnum, pointsused);
				if (flag != 0) {
					lineResult.push_back(linetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
			}
			else if (this->m_nFittingType == 1) {
				vector<cv::Point2d> pointsused;
				InsLine linetemp;
				int flag = caliperGraphicsline.MissingPointsLineFilter_ForceSave2Points(all_EdgePoints, linetemp, this->m_nIgnorePointsnum, pointsused);
				if (flag != 0) {
					lineResult.push_back(linetemp);
					//
					for (int i = 0; i < EdgePoints.size(); i++) {
						if (EdgePoints[i].size() == 0) {
							continue;
						}
						for (cv::Point2d point : pointsused) {
							if (insmathobject.distancepointpoint(point, EdgePoints[i][0]) < 0.1) {
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
			}
			else {
				caliperGraphicsline.RansacLineFiler(all_EdgePoints, ExcepetEdgePoints, m_dSigma, m_nMaxiterations);              //sigma,最大迭代次数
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
								IfOnLineresult[i] = 1;
							}
						}
					}
				}
				//
				nSize = all_EdgePoints.size() - 1;
				//
				cv::fitLine(all_EdgePoints, lines, cv::DIST_L2, 0, 0.01, 0.01);                      // 距离类型,距离参数,径向的精度参数,角度精度参数
				double dK = lines[1] / lines[0];
				double dB = lines[3] - dK * lines[2];
				//
				cv::Point2d pdfitLineP1 = cv::Point2d(all_EdgePoints[0].x, dK * (all_EdgePoints[0].x - lines[2]) + lines[3]);
				cv::Point2d pdfitLineP2 = cv::Point2d(all_EdgePoints[nSize].x, dK * (all_EdgePoints[nSize].x - lines[2]) + lines[3]);
				cv::Point2d pdP11(0, 0), pdP22(0, 0);
				//计算拟合线与沿测量角方向经过边缘点的直线的交点。
				GetEndPointsOfLine(all_EdgePoints[0], m_dAngle - PI / 2, m_dMeasureLength1, pdP11, pdP22);
				pdStart = GetIntersectionOfLines(pdfitLineP1, pdfitLineP2, pdP11, pdP22);
				GetEndPointsOfLine(all_EdgePoints[nSize], m_dAngle - PI / 2, m_dMeasureLength1, pdP11, pdP22);
				pdEnd = GetIntersectionOfLines(pdfitLineP1, pdfitLineP2, pdP11, pdP22);
				dAngle = GetAngleVecWithX(pdStart, pdEnd);
				//
				InsLine lineresulttemp(cv::Point2f(pdStart), dAngle);
				lineResult.push_back(lineresulttemp);
			}
		}
	}


	//【3】开始计算拟合误差
	Distances.clear();
	RMS = 0;
	if (lineResult.size()>0) {
		for (int i = 0; i < EdgePoints.size(); i++) {
			if (m_nIfEdgePair == 0) {
				if (EdgePoints[i].size() > 0) {
					Distances.push_back(insmathobject.distancepointline(EdgePoints[i][0].x, EdgePoints[i][0].y, lineResult[0]));
				}
				else {
					Distances.push_back(-1);
				}
			}
			else {
				if (EdgePoints[i].size() > 0) {
					Distances.push_back(insmathobject.distancepointline(EdgePoints[i][0].x, EdgePoints[i][0].y, lineResult[0]));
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
	for (int i = 0; i < Distances.size();i++) {
		if (Distances[i] > -0.5) {
			RMSNum++;
			RMSPOW += Distances[i] * Distances[i];
		}
	}
	RMS = sqrt(RMSPOW/ RMSNum);

	//整理输出直线上两点为第一个和最后一个caliper中心到结果直线的垂足
	//
	double angleinput = insmathobject.AnglePointPoint(this->m_dStartx_line_Ins, this->m_dStarty_line_Ins, this->m_dEndx_line_Ins, this->m_dEndy_line_Ins);
	angleinput = insmathobject.normalizeAngle(angleinput);
	//
	linesegmentResult.resize(lineResult.size());
	for (int i = 0; i < lineResult.size();i++) {
		cv::Point2f pstart_, pend_;
		pstart_ = insmathobject.findfoot(lineResult[i], cv::Point2f(this->m_dStartx_line_Ins, this->m_dStarty_line_Ins));
		pend_ = insmathobject.findfoot(lineResult[i], cv::Point2f(this->m_dEndx_line_Ins, this->m_dEndy_line_Ins));
		lineResult[i].start = pstart_;
		lineResult[i].angle = insmathobject.normalizeAngle(insmathobject.AnglePointPoint(pstart_.x, pstart_.y, pend_.x, pend_.y));
		//
		//if (abs(lineResult[i].angle- angleinput)< abs(lineResult[i].angle+PI - angleinput) || abs(lineResult[i].angle - angleinput) < abs(lineResult[i].angle - PI - angleinput)) {
		//	lineResult[i].angle = insmathobject.normalizeAngle(lineResult[i].angle + PI);
		//}
		////
		linesegmentResult[i].start = pstart_;
		linesegmentResult[i].end = pend_;
	}
	

	//delete[] c_ScoreFunctions;
	//delete[] c_ScoreFunctionsPair;

	return true;
}




bool MetrologyLineIns::run(cv::Mat& ImageInput,cv::Point2d start, cv::Point2d end) {
	//【1】计算卡尺位置信息
	caliperGraphicsline.CreateCaliper(ImageInput, cv::Point2d(start.x, start.y),
		cv::Point2d(end.x, end.y), m_dMeasureLength1, m_dMeasureLength2, m_dSigma, m_nThreshold, m_nPolarity, m_nCalipersNum);
	calipersInputins.clear();
	for (int i = 0;i< caliperGraphicsline.Calipers.size();i++) {
		ccInsSearchRegion sr;
		sr.CenterX = caliperGraphicsline.Calipers[i].center.x;
		sr.CenterY = caliperGraphicsline.Calipers[i].center.y;
		sr.Angle = caliperGraphicsline.Calipers[i].angle;
		sr.Width_SearchLength = m_dMeasureLength1;
		sr.Height_Projection = m_dMeasureLength2;
		calipersInputins.push_back(sr);
	}
	//【2】
	return this->run(ImageInput);
}