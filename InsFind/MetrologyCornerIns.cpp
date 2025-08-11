#include"pch.h"
#include"MetrologyCornerIns.h"





MetrologyCornerIns::MetrologyCornerIns() {
	IfLine0 = 0;
	IfLine1 = 0;
	IfCorner = 0;
}




bool MetrologyCornerIns::set_parameters(ParamNamesFindCorner_Ins ParamNamesFindCorner, vector<double> CenterXs_0, vector<double> CenterYs_0, vector<double> Angles_0,
	vector<double> Width_SearchLengths_0, vector<double> Height_Projections_0, vector<double> CenterXs_1, vector<double> CenterYs_1, vector<double> Angles_1,
	vector<double> Width_SearchLengths_1, vector<double> Height_Projections_1) {
	//
	IfLine0 = 0;
	IfLine1 = 0;
	IfCorner = 0;
	//
	ParamNamesFindLine_Ins ParamNamesFindLine;
	ParamNamesFindLine.Width_SearchLength_caliper_Ins = ParamNamesFindCorner.Width_SearchLength_caliper_Ins;
	ParamNamesFindLine.Height_Projection_caliper_Ins = ParamNamesFindCorner.Height_Projection_caliper_Ins;
	ParamNamesFindLine.Sigma_caliper_Ins = ParamNamesFindCorner.Sigma_caliper_Ins;
	ParamNamesFindLine.Threshold_caliper_Ins = ParamNamesFindCorner.Threshold_caliper_Ins;
	ParamNamesFindLine.CalipersNum_line_Ins = ParamNamesFindCorner.CalipersNum_line_Ins;
	ParamNamesFindLine.IfEdgePair_line_Ins = ParamNamesFindCorner.IfEdgePair_line_Ins;
	ParamNamesFindLine.EdgePairWidthThreshold_line_Ins = ParamNamesFindCorner.EdgePairWidthThreshold_line_Ins;
	ParamNamesFindLine.EdgePair0Polarity_line_Ins = ParamNamesFindCorner.EdgePair0Polarity_line_Ins;
	ParamNamesFindLine.EdgePair1Polarity_line_Ins = ParamNamesFindCorner.EdgePair1Polarity_line_Ins;
	ParamNamesFindLine.SigmaFitting_line_Ins = ParamNamesFindCorner.SigmaFitting_line_Ins;
	ParamNamesFindLine.Maxiterations_line_Ins = ParamNamesFindCorner.Maxiterations_line_Ins;
	ParamNamesFindLine.IgnorePointsnum_line_Ins = ParamNamesFindCorner.IgnorePointsnum_line_Ins;
	ParamNamesFindLine.ScoreFunctions = ParamNamesFindCorner.ScoreFunctions;
	ParamNamesFindLine.ScoreFunctionsNum = ParamNamesFindCorner.ScoreFunctionsNum;
	ParamNamesFindLine.ScoreFunctions_coffes = ParamNamesFindCorner.ScoreFunctions_coffes;
	ParamNamesFindLine.ScoreFunctionsPair = ParamNamesFindCorner.ScoreFunctionsPair;
	ParamNamesFindLine.ScoreFunctionsPairNum = ParamNamesFindCorner.ScoreFunctionsPairNum;
	ParamNamesFindLine.ScoreFunctionsPair_coffes = ParamNamesFindCorner.ScoreFunctionsPair_coffes;
	ParamNamesFindLine.FittingType = ParamNamesFindCorner.FittingType;
	//【直线0】
	ParamNamesFindLine.Startx_line_Ins = ParamNamesFindCorner.Startx_line_Ins_0;
	ParamNamesFindLine.Starty_line_Ins = ParamNamesFindCorner.Starty_line_Ins_0;
	ParamNamesFindLine.Endx_line_Ins = ParamNamesFindCorner.Endx_line_Ins_0;
	ParamNamesFindLine.Endy_line_Ins = ParamNamesFindCorner.Endy_line_Ins_0;
	ParamNamesFindLine.MeasureAngle_line_Ins = ParamNamesFindCorner.MeasureAngle_line_Ins_0;
	findlinetool0.set_parameters(ParamNamesFindLine, CenterXs_0,CenterYs_0, Angles_0, Width_SearchLengths_0, Height_Projections_0);
	//【直线1】
	ParamNamesFindLine.Startx_line_Ins = ParamNamesFindCorner.Startx_line_Ins_1;
	ParamNamesFindLine.Starty_line_Ins = ParamNamesFindCorner.Starty_line_Ins_1;
	ParamNamesFindLine.Endx_line_Ins = ParamNamesFindCorner.Endx_line_Ins_1;
	ParamNamesFindLine.Endy_line_Ins = ParamNamesFindCorner.Endy_line_Ins_1;
	ParamNamesFindLine.MeasureAngle_line_Ins = ParamNamesFindCorner.MeasureAngle_line_Ins_1;
	findlinetool1.set_parameters(ParamNamesFindLine, CenterXs_1, CenterYs_1, Angles_1, Width_SearchLengths_1, Height_Projections_1);
	//
	return true;
}







bool MetrologyCornerIns::run(cv::Mat& ImageInput) {
	//
	IfLine0 = 0;
	IfLine1 = 0;
	IfCorner = 0;
	//
	if (ImageInput.data==nullptr) {
		return false;
	}
	//
	findlinetool0.run(ImageInput);
	if (findlinetool0.lineResult.size()>0) {
		this->lineresult0 = findlinetool0.lineResult[0];
		this->segmentresult0 = findlinetool0.linesegmentResult[0];
		IfLine0 = 1;
	}
	//
	findlinetool1.run(ImageInput);
	if (findlinetool1.lineResult.size() > 0) {
		this->lineresult1 = findlinetool1.lineResult[0];
		this->segmentresult1 = findlinetool1.linesegmentResult[0];
		IfLine1 = 1;
	}
	//
	if (IfLine0!=0 && IfLine1 != 0) {
		int numpoints;
		double x,  y,  angle;
		insmatobject.IntersectLineLine(this->lineresult0, this->lineresult1, numpoints,x, y, angle);
		if (numpoints>0) {
			cornerresult.x = x;
			cornerresult.y = y;
			IfCorner = 1;
		}
	}
	//
	return true;
}