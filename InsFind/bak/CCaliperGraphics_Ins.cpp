#include"pch.h"
#include "CCaliperGraphics_Ins.h"
#include "Generic.h"

//返回从大到小排第（sort）的值在v中的索引
int findSortIndex(vector<double> v, int sort) {
	if (sort<0 || sort>v.size() - 1 || v.size()==0) {
		return -1;
	}
	//查找排序第sort的值
	int sort1 = v.size() - sort - 1;
	vector<double> v1(v);
	for (int i = v1.size() - 1; i >= sort1; i--) {
		for (int j = 0; j < i; j++) {
			if (v1[j] > v1[j + 1]) {
				double temp = v1[j];
				v1[j] = v1[j + 1];
				v1[j + 1] = temp;
			}
		}
	}
	double value = v1[sort1];
	//算value在v中的索引
	for (int i = 0; i < v.size(); i++) {
		if (abs(v[i] - value) < 0.00001) {
			return i;
		}
	}
	return -1;
}




//【1】
CCalipers_Ins::CCalipers_Ins()
{
	//运行参数
	m_dMeasureLength1 = 20;
	m_dMeasureLength2 = 10;
	m_dSigma = 1;
	m_nThreshold = 5;
	m_nPolarity = 0;
	//边缘对参数
	m_nIfEdgePair = 0;
	m_nEdgePairWidthThreshold = 10;
	m_nEdgePair0Translation_caliper = 0;
	m_nEdgePair1Translation_caliper = 0;
	//当前卡尺信息
	m_nCaliperCenterx = 0;
	m_nCaliperCentery = 0;
	m_nCaliperAngle = 0;
	//////【0608新增】
    //[打分相关：启动哪个打分函数]
    //单边缘计分
	m_ScoreFunctions = {};
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = {};
	//[返回的最大点数]
	m_nMaxPointsnum = 1;
	//
	calipersInputins = vector<ccInsSearchRegion>();
}

CCalipers_Ins::CCalipers_Ins(ParamNamesCaliper_Ins ParamNamesCaliper)
{
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsNum;i++) {
		m_ScoreFunctions.push_back(ParamNamesCaliper.ScoreFunctions[i]);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesCaliper.ScoreFunctionsPair[i]);
	}
	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//
	calipersInputins = vector<ccInsSearchRegion>();
}


//【3】
bool CCalipers_Ins::IsPointInCircle(Point2d pdCenter, Point2d pdPoint)
{
	return  GetPPDistance(pdCenter, pdPoint) <= m_nCircleSize;
}



//【9】创建单个卡尺，获取单组点集
//dAngle为弧度
void CCalipers_Ins::CreateCaliper(Point2d pdCenter, double dAngle) {
	//保存卡尺
	CaliperResult = InsRectangleAffine(pdCenter, Size2f(m_dMeasureLength1, m_dMeasureLength2), dAngle);
}



void CCalipers_Ins::FindPoint(Mat& ImageInput, Point2d pdCenter, double dAngle) {
	//
	m_vdEdgeGradient.clear();
	vector<Edge1D_Result>edges;
	//
	EdgePoints_Posi.clear();
	EdgeGradient_Posi.clear();
	EdgePoints_Nega.clear();
	EdgeGradient_Nega.clear();
	//
	if ((m_nIfEdgePair == 0 && (m_nPolarity == 0)) || (m_nIfEdgePair == 1 && (m_nEdgePair0Translation_caliper == 0 || m_nEdgePair1Translation_caliper == 0))) {
		//【1】不限极性
		edges = Get1DEdge(ImageInput,Translation::All, Selection::All,dAngle);  //Selection::All
		for (int i = 0; i < edges.size(); i++)
		{
			EdgePoints_Posi.push_back(edges[i].m_pdEdgePoint);
			EdgeGradient_Posi.push_back(edges[i].m_dGradient);
		}
	}
	else {
		//【2】限制极性
		//【2-1】正极性
		if ((m_nIfEdgePair == 0 && (m_nPolarity >= 0)) || (m_nIfEdgePair == 1 && (m_nEdgePair0Translation_caliper >= 0 || m_nEdgePair1Translation_caliper >= 0))) {
			if (m_nIfEdgePair == 0) {
				edges = Get1DEdge(ImageInput, Translation::Poisitive, Selection::All, dAngle);
				for (int i = 0; i < edges.size(); i++)
				{
					EdgePoints_Posi.push_back(edges[i].m_pdEdgePoint);
					EdgeGradient_Posi.push_back(edges[i].m_dGradient);
				}
			}
			else {
				edges = Get1DEdge(ImageInput, Translation::Poisitive, Selection::All, dAngle);
				for (int i = 0; i < edges.size(); i++)
				{
					EdgePoints_Posi.push_back(edges[i].m_pdEdgePoint);
					EdgeGradient_Posi.push_back(edges[i].m_dGradient);
				}
			}
		}
		//【2-2】负极性
		if ((m_nIfEdgePair == 0 && (m_nPolarity <= 0)) || (m_nIfEdgePair == 1 && (m_nEdgePair0Translation_caliper <= 0 || m_nEdgePair1Translation_caliper <= 0))) {
			if (m_nIfEdgePair == 0) {
				vector<Edge1D_Result> edges1 = Get1DEdge(ImageInput, Translation::Negative, Selection::All, dAngle);
				for (int i = 0; i < edges1.size(); i++)
				{
					EdgePoints_Nega.push_back(edges1[i].m_pdEdgePoint);
					EdgeGradient_Nega.push_back(edges1[i].m_dGradient);
				}
			}
			else {
				vector<Edge1D_Result> edges1 = Get1DEdge(ImageInput, Translation::Negative, Selection::All, dAngle);
				for (int i = 0; i < edges1.size(); i++)
				{
					EdgePoints_Nega.push_back(edges1[i].m_pdEdgePoint);
					EdgeGradient_Nega.push_back(edges1[i].m_dGradient);
				}
			}
		}
	}
}


void CCalipers_Ins::run(Mat& ImageInput,Point2d pdCenter, double dAngle) {


	EdgePoints_Posi.clear();
	EdgePoints_Nega.clear();
	//
	//
	EdgePointsAll.clear();
	ContrastsAll.clear();
	PositionsAll.clear();
	PositionXsAll.clear();
	PositionYsAll.clear();
	//单边缘打分
	ScoresConstrastAll.clear();
	ScoresPositionAll.clear();
	ScoresPositionNegAll.clear();
	ScoresPositionPosiAll.clear();
	//边缘对相关（预留接口）
	ScoresPositionPairAll.clear();
	ScoresPositionPairNegAll.clear();
	ScoresSizeDiffPairAll.clear();
	ScoresSizeDiffPairAsymAll.clear();
	ScoresSizePairAll.clear();
	ScoresStrobePairAll.clear();
	//
	ScoresAll.clear();
	IfEdgeSelected.clear();

	//将角度矫正成逆时针0~360
	dAngle = - dAngle;
	if (dAngle<0) {
		dAngle = PI*2 + dAngle;
	}



	//找点
	//CreateCaliper(pdCenter, dAngle);
	CaliperResult = InsRectangleAffine(pdCenter, Size2f(m_dMeasureLength1, m_dMeasureLength2), dAngle);
	FindPoint(ImageInput,pdCenter, dAngle);
	//计算卡尺主轴的起始点
	cv::Point2d caliperstartpoint = cv::Point2d(pdCenter.x - cos(-dAngle) * 0.5 * m_dMeasureLength1,
		pdCenter.y - sin(-dAngle) * 0.5 * m_dMeasureLength1);




	//[2023.03.10]对选中的点进行筛选
	if (m_nIfEdgePair==0) {
		//【1】搜索单边缘
		if (m_nPolarity >0) {
			//正极性
			if (EdgePoints_Posi.size()==0) {
				return;
			}
			else {
				////选择对比度最大的点
				//int indexMax = FindABSMaxIndex(EdgeGradient_Posi);
				//EdgePoints.push_back(EdgePoints_Posi[indexMax]);
				//PositionXs.push_back(EdgePoints_Posi[indexMax].x);
				//PositionYs.push_back(EdgePoints_Posi[indexMax].y);
				//Contrasts.push_back(EdgeGradient_Posi[indexMax]);
				//Positions.push_back(distance_pp(EdgePoints_Posi[indexMax],m_pdStart));
				//
				for (int a = 0; a < EdgePoints_Posi.size();a++) {
					EdgePointsAll.push_back(EdgePoints_Posi[a]);
					PositionXsAll.push_back(EdgePoints_Posi[a].x);
					PositionYsAll.push_back(EdgePoints_Posi[a].y);
					ContrastsAll.push_back(EdgeGradient_Posi[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a],m_pdStart));
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Posi[a])/255);
					ScoresPositionAll.push_back(1.-(insmathobject.distancepointpoint(EdgePoints_Posi[a], pdCenter) / (this->m_dMeasureLength1/2)));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / (this->m_dMeasureLength1));
					ScoresPositionPosiAll.push_back(1.-(insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / (this->m_dMeasureLength1)));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizeDiffPairAsymAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size();index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp==0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1/scorenumtemp));
					}

				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Posi.size(), 0);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Posi.size()); a++) {
					int indextemp = findSortIndex(ScoresAll, a);
					//
					if (indextemp != -1) {
						IfEdgeSelected[indextemp] = 1;
					}
				}


			}
		}
		else if (m_nPolarity <0) {
			//负极性
			if (EdgePoints_Nega.size() == 0) {
				return;
			}
			else {
				////选择对比度最大的点
				//int indexMax = FindABSMaxIndex(EdgeGradient_Nega);
				////
				//EdgePoints.push_back(EdgePoints_Nega[indexMax]);
				//PositionXs.push_back(EdgePoints_Nega[indexMax].x);
				//PositionYs.push_back(EdgePoints_Nega[indexMax].y);
				//Contrasts.push_back(EdgeGradient_Nega[indexMax]);
				//Positions.push_back(distance_pp(EdgePoints_Nega[indexMax], m_pdStart) );
				//
				for (int a = 0; a < EdgePoints_Nega.size(); a++) {
					EdgePointsAll.push_back(EdgePoints_Nega[a]);
					PositionXsAll.push_back(EdgePoints_Nega[a].x);
					PositionYsAll.push_back(EdgePoints_Nega[a].y);
					ContrastsAll.push_back(EdgeGradient_Nega[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Nega[a], m_pdStart));
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Nega[a]) / 255);
					ScoresPositionAll.push_back(1.-(insmathobject.distancepointpoint(EdgePoints_Nega[a], pdCenter) / (this->m_dMeasureLength1 / 2)));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Nega[a], caliperstartpoint) / (this->m_dMeasureLength1));
					ScoresPositionPosiAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Nega[a], caliperstartpoint) / (this->m_dMeasureLength1)));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizeDiffPairAsymAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size(); index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp == 0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
					}

				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Nega.size(), 0);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Nega.size()); a++) {
					int indextemp = findSortIndex(ScoresAll, a);
					//
					if (indextemp != -1) {
						IfEdgeSelected[indextemp] = 1;
					}
				}

			}
		}
		else {
		    //全选
			EdgePoints_Posi.insert(EdgePoints_Posi.end(), EdgePoints_Nega.begin(), EdgePoints_Nega.end());
			EdgeGradient_Posi.insert(EdgeGradient_Posi.end(), EdgeGradient_Nega.begin(), EdgeGradient_Nega.end());
			if (EdgePoints_Posi.size() == 0) {
				return;
			}
			else {
				//选择对比度最大的点
				//vector<double> EdgeGradient_PosiAbs;
				//for (int b = 0; b < EdgeGradient_Posi.size(); b++) {
				//	EdgeGradient_PosiAbs.push_back(abs(EdgeGradient_Posi[b]));
				//}
				//int indexMax = FindMaxIndex(EdgeGradient_PosiAbs);
				//int indexMax = FindABSMaxIndex(EdgeGradient_Posi);
				//
				//EdgePoints.push_back(EdgePoints_Posi[indexMax]);
				//PositionXs.push_back(EdgePoints_Posi[indexMax].x);
				//PositionYs.push_back(EdgePoints_Posi[indexMax].y);
				//Contrasts.push_back(EdgeGradient_Posi[indexMax]);
				//Positions.push_back(distance_pp(EdgePoints_Posi[indexMax], m_pdStart));
				//
				for (int a = 0; a < EdgePoints_Posi.size(); a++) {
					EdgePointsAll.push_back(EdgePoints_Posi[a]);
					PositionXsAll.push_back(EdgePoints_Posi[a].x);
					PositionYsAll.push_back(EdgePoints_Posi[a].y);
					ContrastsAll.push_back(EdgeGradient_Posi[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], m_pdStart));
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Posi[a]) / 255);
					ScoresPositionAll.push_back(1.-(insmathobject.distancepointpoint(EdgePoints_Posi[a], pdCenter) / (this->m_dMeasureLength1 / 2)));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / (this->m_dMeasureLength1));
					ScoresPositionPosiAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / (this->m_dMeasureLength1)));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizeDiffPairAsymAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size(); index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp == 0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
					}
				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Posi.size(),0);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Posi.size()); a++) {
					int indextemp = findSortIndex(ScoresAll, a);
					//
					if (indextemp != -1) {
						IfEdgeSelected[indextemp] = 1;
					}
				}

			}
		}
	}

}


void CCalipers_Ins::run(Mat& ImageInput) {
	run(ImageInput,Point2d(m_nCaliperCenterx, m_nCaliperCentery), m_nCaliperAngle);
}



bool CCalipers_Ins::set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, vector<double> CenterXs,vector<double> CenterYs,vector<double> Angles,
vector<double> Width_SearchLengths,vector<double> Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//////【0608新增】
    //[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesCaliper.ScoreFunctions[i]);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesCaliper.ScoreFunctionsPair[i]);
	}
	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//外边传入的卡尺信息
	calipersInputins.clear();
	for (int i = 0; i < CenterXs.size();i++) {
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




bool CCalipers_Ins::set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
	double Width_SearchLengths, double Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//////【0608新增】
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesCaliper.ScoreFunctions[i]);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesCaliper.ScoreFunctionsPair[i]);
	}
	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//外边传入的卡尺信息
	calipersInputins.clear();
	ccInsSearchRegion sr;
	sr.CenterX = CenterXs;
	sr.CenterY = CenterYs;
	sr.Angle = Angles;
	sr.Height_Projection = Height_Projections;
	sr.Width_SearchLength = Width_SearchLengths;
	calipersInputins.push_back(sr);
	return true;
}



/////【2】

int getMinindex(vector<double> tuple) {
	if (tuple.size() < 1) {
		return -1;
	}
	//
	int index = 0;
	double min = tuple[0];
	for (int i = 0; i < tuple.size(); i++) {
		if (tuple[i] < min) {
			min = tuple[i];
			index = i;
		}
	}
	return index;
}

double minvalue(vector<double> tuple) {
	double min = tuple[0];
	for (int i = 0; i < tuple.size();i++) {
		if (tuple[i] < min) {
			min = tuple[i];
		}
	}
	return min;
}

double maxvalue(vector<double> tuple) {
	double max = tuple[0];
	for (int i = 0; i < tuple.size(); i++) {
		if (tuple[i] > max) {
			max = tuple[i];
		}
	}
	return max;
}


void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput,Translation traslation, Selection selection,double dAngle)
{
	double start, time0,time1, time2, time3,time4;
	double start0,time01, time02, time03, time04;
	start = static_cast<double>(getTickCount());

	////【实现1】
	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
	vector<cv::Point2f> rRegionPoints = points_RotatedRect(rMaskRegion);
	////
	//RotatedRect rMaskRegionTrans(cv::Point2d(m_dMeasureLength1 / 2, m_dMeasureLength2 / 2),
	//	Size2f(m_dMeasureLength1, m_dMeasureLength2), RAD2DEG(0));
	//vector<cv::Point2f> rRegionPointsTrans = points_f(rMaskRegionTrans);
	////
	//vector<Point2f> src{ rRegionPoints[0] ,rRegionPoints[1] ,rRegionPoints[2] };
	//vector<Point2f> dst{ rRegionPointsTrans[0] ,rRegionPointsTrans[1] ,rRegionPointsTrans[2] };
	////
	//Mat M = cv::getAffineTransform(src, dst);
	//Mat CaliperGrayval1;
	//warpAffine(ImageInput, CaliperGrayval1, M, Size2d(m_dMeasureLength1, m_dMeasureLength2), INTER_LINEAR);   //INTER_CUBIC
	//time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;

	////【实现2】
	//start0 = static_cast<double>(getTickCount());
	////[1]【原图向结果图仿射】旋转的中心点为ToOrigin，旋转角度为dAngle，旋转后的平移为-ToOrigin.x,-ToOrigin.y
	//double _angle = -dAngle;   //cv::RotatedRect的angle为角度，此处强转为rad
	//float b = (float)cos(_angle)*0.5f;
	//float a = (float)sin(_angle)*0.5f;
	//int offset__x = CaliperResult.center.x + a * m_dMeasureLength2 - b * m_dMeasureLength1;
	//int offset__y = CaliperResult.center.y - b * m_dMeasureLength2 - a * m_dMeasureLength1;
	////[2]创建结果图，并向原图仿射
	//cv::Mat CaliperGrayval11 = cv::Mat(ceil(m_dMeasureLength2), ceil(m_dMeasureLength1),CV_8UC1);
	//b = (float)cos(-dAngle);
	//a = (float)sin(-dAngle);
	////Mat Imagedis_Input = ImageInput.clone();
	////DrawRectangle(Imagedis_Input, rMaskRegion,255,1);
	////Mat Imagedis_Out = ImageInput.clone();
	//
	//for (int r = 0; r < ceil(m_dMeasureLength2);r++) {
	//	for (int c = 0; c < ceil(m_dMeasureLength1); c++) {
	//		//cv::Point ori;
	//		//ori.x = c * b - r * a + offset__x;
	//		//ori.y = c * a + r * b + offset__y;
	//		CaliperGrayval11.at<uchar>(r, c) = ImageInput.at<uchar>(c * a + r * b + offset__y, c * b - r * a + offset__x);
	//		//Imagedis_Out.at<uchar>(ori) = 255;
	//	}
	//}


   //【实现3】实现2的基础加速版本1
	//start0 = static_cast<double>(getTickCount());
	////[1]【原图向结果图仿射】旋转的中心点为ToOrigin，旋转角度为dAngle，旋转后的平移为-ToOrigin.x,-ToOrigin.y
	//float b = cos(-dAngle);
	//float a = sin(-dAngle);
	//int ceil_m_dMeasureLength2 = ceil(m_dMeasureLength2);
	//int ceil_m_dMeasureLength1 = ceil(m_dMeasureLength1);
	//int offset__x = CaliperResult.center.x + a * 0.5f * ceil_m_dMeasureLength2 - b * 0.5f * ceil_m_dMeasureLength1;
	//int offset__y = CaliperResult.center.y - b * 0.5f * ceil_m_dMeasureLength2 - a * 0.5f * ceil_m_dMeasureLength1;
	////[2]创建结果图，并向原图仿射
	//cv::Mat CaliperGrayval1(ceil_m_dMeasureLength2, ceil_m_dMeasureLength1, CV_8UC1, ceil_m_dMeasureLength1);
	//uchar* data = CaliperGrayval1.data;
	//int temp, tempa, tempb;
	//for (int r = 0; r < ceil_m_dMeasureLength2; r++) {
	//	//uchar* data = CaliperGrayval1.ptr<uchar>(r);
	//	temp = r * ceil_m_dMeasureLength1;
	//	tempa = r * a;
	//	tempb = r * b + offset__y;
	//	for (int c = 0; c < ceil_m_dMeasureLength1; c++) {
	//		data[temp+c] = ImageInput.at<uchar>(c * a + tempb, c * b - tempa + offset__x);
	//	}
	//}
	//time03 = ((double)getTickCount() - start0) / getTickFrequency() * 1000;



	////【实现4】实现2的加速版本2
	start0 = static_cast<double>(getTickCount());
	newStartIndex = 2;
	newEndIndex = m_dMeasureLength1 - 2;
	//
	Mat CaliperGrayval1;
	//【*】判断卡尺是否出界，找到rMaskRegion上边和下边与图像边缘的交点
	if (rRegionPoints[0].x<0 || rRegionPoints[0].x >ImageInput.cols - 1 ||
		rRegionPoints[0].y<0 || rRegionPoints[0].y >ImageInput.rows - 1 ||
		rRegionPoints[1].x<0 || rRegionPoints[1].x >ImageInput.cols - 1 ||
		rRegionPoints[1].y<0 || rRegionPoints[1].y >ImageInput.rows - 1 ||
		rRegionPoints[2].x<0 || rRegionPoints[2].x >ImageInput.cols - 1 ||
		rRegionPoints[2].y<0 || rRegionPoints[2].y >ImageInput.rows - 1 ||
		rRegionPoints[3].x<0 || rRegionPoints[3].x >ImageInput.cols - 1 ||
		rRegionPoints[3].y<0 || rRegionPoints[3].y >ImageInput.rows - 1) {

		RotatedRect rMaskRegionTrans(cv::Point2d(m_dMeasureLength1 / 2, m_dMeasureLength2 / 2),
			Size2f(m_dMeasureLength1, m_dMeasureLength2), RAD2DEG(0));
		vector<cv::Point2f> rRegionPointsTrans = points_RotatedRect(rMaskRegionTrans);
		//
		vector<Point2f> src{ rRegionPoints[0] ,rRegionPoints[1] ,rRegionPoints[2] };
		vector<Point2f> dst{ rRegionPointsTrans[0] ,rRegionPointsTrans[1] ,rRegionPointsTrans[2] };
		//
		Mat M = cv::getAffineTransform(src, dst);
		//
		warpAffine(ImageInput, CaliperGrayval1, M, Size2d(m_dMeasureLength1, m_dMeasureLength2), INTER_CUBIC);   //INTER_CUBIC    INTER_NEAREST
		time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	}
	else {
		//【实现方式1】
		//[1]【原图向结果图仿射】旋转的中心点为ToOrigin，旋转角度为dAngle，旋转后的平移为-ToOrigin.x,-ToOrigin.y
		float b = cos(-dAngle);
		float a = sin(-dAngle);
		int ceil_m_dMeasureLength2 = ceil(m_dMeasureLength2);
		int ceil_m_dMeasureLength1 = ceil(m_dMeasureLength1);
		int offset__x = rRegionPoints[1].x;
		int offset__y = rRegionPoints[1].y;
		//[2]创建结果图，并向原图仿射
		CaliperGrayval1 = cv::Mat(ceil_m_dMeasureLength2, ceil_m_dMeasureLength1, CV_8UC1, ceil_m_dMeasureLength1);
		uchar* data = CaliperGrayval1.data;
		//
		int temp, tempa, tempb;
		if (ImageInput.type()==CV_8U) {
			for (int r = 0; r < ceil_m_dMeasureLength2; r++) {
				temp = r * ceil_m_dMeasureLength1;
				tempa = r * a;
				tempb = r * b + offset__y;
				for (int c = 0; c < ceil_m_dMeasureLength1; c++) {
					data[temp + c] = ImageInput.at<uchar>(c * a + tempb, c * b - tempa + offset__x);
				}
			}
		}
		else {
			for (int r = 0; r < ceil_m_dMeasureLength2; r++) {
				temp = r * ceil_m_dMeasureLength1;
				tempa = r * a;
				tempb = r * b + offset__y;
				for (int c = 0; c < ceil_m_dMeasureLength1; c++) {
					data[temp + c] = ImageInput.at<ushort>(c * a + tempb, c * b - tempa + offset__x);
				}
			}
		}


		//【实现方式2】
		//RotatedRect rMaskRegionTrans(cv::Point2d(m_dMeasureLength1 / 2, m_dMeasureLength2 / 2),
		//	Size2f(m_dMeasureLength1, m_dMeasureLength2), RAD2DEG(0));
		//vector<cv::Point2f> rRegionPointsTrans = points_f(rMaskRegionTrans);
		////
		//vector<Point2f> src{ rRegionPoints[0] ,rRegionPoints[1] ,rRegionPoints[2] };
		//vector<Point2f> dst{ rRegionPointsTrans[0] ,rRegionPointsTrans[1] ,rRegionPointsTrans[2] };
		////
		//Mat M = cv::getAffineTransform(src, dst);
		////
		//warpAffine(ImageInput, CaliperGrayval1, M, Size2d(m_dMeasureLength1, m_dMeasureLength2), INTER_NEAREST);   //INTER_CUBIC
		//time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;


		////【实现方式3】
		////[1]【原图向结果图仿射】旋转的中心点为ToOrigin，旋转角度为dAngle，旋转后的平移为-ToOrigin.x,-ToOrigin.y
		//float b = cos(-dAngle);
		//float a = sin(-dAngle);
		//int ceil_m_dMeasureLength2 = ceil(m_dMeasureLength2);
		//int ceil_m_dMeasureLength1 = ceil(m_dMeasureLength1);
		//int offset__x = rRegionPoints[1].x;
		//int offset__y = rRegionPoints[1].y;
		////[2]创建结果图，并向原图仿射
		//CaliperGrayval1 = cv::Mat(ceil_m_dMeasureLength2, ceil_m_dMeasureLength1, CV_8UC1, ceil_m_dMeasureLength1);
		//uchar* data = CaliperGrayval1.data;
		////
		//int temp, tempa, tempb;
		//for (int r = 0; r < ceil_m_dMeasureLength2; r++) {
		//	for (int c = 0; c < ceil_m_dMeasureLength1; c++) {
		//		cv::Point p(c * b - r * a + offset__x, c * a + r * b + offset__y);
		//		data[r * ceil_m_dMeasureLength1 + c] = ImageInput.at<uchar>(p);
		//	}
		//}
	}
	
	time03 = ((double)getTickCount() - start0) / getTickFrequency() * 1000;






	//【3】处理越出图像范围的卡尺，获取图像范围内
	//newStartIndex = 2;
	//newEndIndex = m_dMeasureLength1 - 2;
	//【*】判断卡尺是否出界，找到rMaskRegion上边和下边与图像边缘的交点
	if (rRegionPoints[0].x<0 || rRegionPoints[0].x >ImageInput.cols-1||
		rRegionPoints[0].y<0 || rRegionPoints[0].y >ImageInput.rows - 1||
		rRegionPoints[1].x<0 || rRegionPoints[1].x >ImageInput.cols - 1 ||
		rRegionPoints[1].y<0 || rRegionPoints[1].y >ImageInput.rows - 1||
		rRegionPoints[2].x<0 || rRegionPoints[2].x >ImageInput.cols - 1 ||
		rRegionPoints[2].y<0 || rRegionPoints[2].y >ImageInput.rows - 1 ||
		rRegionPoints[3].x<0 || rRegionPoints[3].x >ImageInput.cols - 1 ||
		rRegionPoints[3].y<0 || rRegionPoints[3].y >ImageInput.rows - 1) {

		vector <vector<cv::Point2d>> PointsPosi;
		vector <vector<cv::Point2d>> PointsNega;
		for (int i = 0; i < m_dMeasureLength1;i+=2) {
			RotatedRect rRect(CaliperResult.center, Size2f(m_dMeasureLength1 - i, m_dMeasureLength2), -RAD2DEG(dAngle));
			vector<cv::Point2f> pointsAll = points_RotatedRect(rRect);
			PointsPosi.push_back({ pointsAll[0],pointsAll[1] });
			PointsNega.push_back({ pointsAll[2],pointsAll[3] });
		}
		reverse(PointsNega.begin(), PointsNega.end());
		PointsPosi.insert(PointsPosi.end(), PointsNega.begin(), PointsNega.end());
		//【*1】起始边：rRegionPoints[0],rRegionPoints[1]
		for (int i = 0; i < PointsPosi.size(); i++) {
			if (PointsPosi[i][0].x >= 0 && PointsPosi[i][0].x < ImageInput.cols &&
				PointsPosi[i][0].y >= 0 && PointsPosi[i][0].y < ImageInput.rows &&
				PointsPosi[i][1].x >= 0 && PointsPosi[i][1].x < ImageInput.cols &&
				PointsPosi[i][1].y >= 0 && PointsPosi[i][1].y < ImageInput.rows) {
				newStartIndex = i+2;
				break;
			}
		}
		//【*2】终止边：rRegionPoints[2],rRegionPoints[3]
		for (int i = PointsPosi.size()-1; i >=0; i--) {
			if (PointsPosi[i][0].x >= 0 && PointsPosi[i][0].x < ImageInput.cols &&
				PointsPosi[i][0].y >= 0 && PointsPosi[i][0].y < ImageInput.rows &&
				PointsPosi[i][1].x >= 0 && PointsPosi[i][1].x < ImageInput.cols &&
				PointsPosi[i][1].y >= 0 && PointsPosi[i][1].y < ImageInput.rows) {
				newEndIndex = i-2;
				break;
			}
		}
	}


	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());


	//【4】灰度平滑
	Mat CaliperGrayval;
	reduce(CaliperGrayval1, CaliperGrayval, 0, REDUCE_AVG, CV_32FC1);
	

	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());


	if (newStartIndex<= CaliperGrayval.cols) {
		for (int i = 0; i < newStartIndex; i++) {
			CaliperGrayval.at<float>(0, i) = CaliperGrayval.at<float>(0, newStartIndex);
		}
	}
	if (newEndIndex>=0) {
		for (int i = newEndIndex; i < CaliperGrayval.cols; i++) {
			CaliperGrayval.at<float>(0, i) = CaliperGrayval.at<float>(0, newEndIndex);
		}
	}

	int ksizetemp = m_dSigma * 2 + 1;
	if (ksizetemp> CaliperGrayval.cols) {
		GaussianBlur(CaliperGrayval, CaliperGrayval, Size(ksizetemp, 1), 0.3 * ((ksizetemp - 1) * 0.5 - 1) + 0.8, 0);
	}
	else if (CaliperGrayval.cols>3) {
		GaussianBlur(CaliperGrayval, CaliperGrayval, Size(3, 1), 0.3 * ((ksizetemp - 1) * 0.5 - 1) + 0.8, 0);
	}
	else {
		CaliperGrayval = CaliperGrayval.clone();
	}
	

	time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());



	float* CaliperGrayvaldata = CaliperGrayval.ptr<float>(0);;
	//【5】计算差分
	//输出项：ProjectionFilteredValues
	ProjectionFilteredValues.clear();
	for (int i = 0; i < CaliperGrayval.cols; i++) {
		//ProjectionFilteredValues.push_back(CaliperGrayval.at<double>(0, i));
		ProjectionFilteredValues.push_back(CaliperGrayvaldata[i]);
	}
	



	//输出项：GradientValues
	Sobel(CaliperGrayval, CaliperGrayval, CV_32FC1, 1, 0, 1);
	//
	GradientValues.clear();
	for (int i = 0; i < CaliperGrayval.cols; i++) {
		//GradientValues.push_back(CaliperGrayval.at<double>(0, i));
		GradientValues.push_back(CaliperGrayvaldata[i]);
	}



	//【6】
	//double* ptr = CaliperGrayval.ptr<double>(0);
	m_vpCandidate.clear();
	m_vEdgesResult.clear();
	//【6-1】满足阈值条件、极性条件
	int index_start = max(2, newStartIndex);
	int index_end = min(CaliperGrayval.cols - 2, newEndIndex);
	if (traslation == Translation::Poisitive) {
		for (int i = index_start; i < index_end; i++)
		{
			if (CaliperGrayvaldata[i] >= m_nThreshold)
			{
				m_vpCandidate.push_back(Point2d(i, CaliperGrayvaldata[i]));
			}
		}
	}
	else if (traslation == Translation::Negative) {
		for (int i = index_start; i < index_end; i++)
		{
			if (-CaliperGrayvaldata[i] >= m_nThreshold)
			{
				m_vpCandidate.push_back(Point2d(i, CaliperGrayvaldata[i]));
			}
		}
	}
	else {
		for (int i = index_start; i < index_end; i++)
		{
			if (abs(CaliperGrayvaldata[i]) >= m_nThreshold)
			{
				m_vpCandidate.push_back(Point2d(i, CaliperGrayvaldata[i]));
			}
		}
	}

	if (this->m_vpCandidate.size() == 0) {
		return;
	}
	//【6-2】满足selection条件
	if (selection == Selection::Fisrt)
	{
		m_vpCandidate.erase(m_vpCandidate.begin() + 1, m_vpCandidate.end());
	}
	else if (selection == Selection::Last)
	{
		m_vpCandidate.erase(m_vpCandidate.begin(), m_vpCandidate.end() - 1);
	}
	else if (selection == Selection::Strongest)
	{
		Point2d pdMax(0, 0);
		double dGradientMax = 0;
		for (Point2d item : m_vpCandidate)
		{
			if (abs(item.y) >= dGradientMax)
			{
				pdMax = item;
				dGradientMax = abs(item.y);
			}
		}
		m_vpCandidate.clear();
		m_vpCandidate.push_back(pdMax);
	}
	else if (selection == Selection::weakest)
	{
		Point2d pdMin(0, 99999999);
		for (Point2d item : m_vpCandidate)
		{
			if (abs(item.y) <= pdMin.y)
			{
				pdMin.y = abs(item.y);
				pdMin.x = item.x;
			}
		}
		m_vpCandidate.clear();
		m_vpCandidate.push_back(pdMin);
	}
	if (m_vpCandidate.size() == 0) {
		return;
	}
	//输出取点结果
	double dEdgex = 0, dEdgey = 0;
	for (Point2d item : m_vpCandidate)
	{
		if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001)
		{
			dEdgex = m_pdStart.x;
			dEdgey = m_pdStart.y - sin(dAngle) * item.x;
		}
		else
		{
			dEdgex = m_pdStart.x + cos(dAngle)* item.x;
			dEdgey = m_dK * dEdgex + m_dB;
		}
		m_vEdgesResult.push_back(Edge1D_Result(Point2d(dEdgex, dEdgey), item.y));
	}
}





vector<Edge1D_Result> CCalipers_Ins::Get1DEdge(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
{
	if (ImageInput.empty())
	{
		return vector<Edge1D_Result>();
	}
	if (ImageInput.channels() > 1)
	{
		cvtColor(ImageInput, ImageInput, COLOR_BGR2GRAY);
	}
	m_vEdgesResult.clear();
	GetEndPointsOfLine(CaliperResult.center, dAngle, m_dMeasureLength1, m_pdStart, m_pdEnd);
	m_dK = GetLineSlope(m_pdStart, m_pdEnd);
	m_dB = m_pdStart.y - m_dK * m_pdStart.x;
	//
	GetEdgeFromCaliper(ImageInput,traslation, selection, dAngle);
	return m_vEdgesResult;
}



