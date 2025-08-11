#include"pch.h"
#include"PixelMapTool.h"


////////////////////////////////////////////////////////////////////////【1.控制函数】
PixelMapTool::PixelMapTool() {
	this->OutputInverted = 0;;
	this->OutputScale = 1.0;
	this->OutputOffset = 0;
	this->TransType = 0;
	//
	this->Algorithm = 0;   //0-minmax,1-tails,2-meanstdder,4-typerange =
	this->LowTailFraction = 0;
	this->HighTailFraction = 0;
	this->LowPadFraction = 0.01;
	this->HighPadFraction = 0.01;
	this->LowStdDerMultiplier  = -5;
	this->HighStdDerMultiplier = 3;
	//
	this->MaxRangeMultiplier = 1;
	this->Output1Fraction = 0;
	this->Output2Fraction = 0;
	this->OutputRange = 0;            //0-full,1-fullinverted,2-customrelative
	//
	this->DefaultGrayval = 0;       //16range图的默认值
}




PixelMapTool::PixelMapTool(ParamNamesPixelMap params) {
	this->OutputInverted = params.OutputInverted;
	this->OutputScale = params.OutputScale;
	this->DefaultGrayval = params.DefaultGrayval;       //16range图的默认值
	//
	if (params.InputDepth==0) {
		//输入8grey,只支持8greyto8grey
		this->TransType = 0;
	}
	else if (params.InputDepth == 1) {
		//输入16grey
		if (params.OutputDepth==0) {
			//16greyto8grey
			this->TransType = 2;
		}
		else {
			//16greyto16grey
			this->TransType = 1;
		}
	}
	else {
		//输入16range
		if (params.OutputDepth == 0) {
			//16rangeto8grey
			this->TransType = 4;
		}
		else {
			//16rangeto16grey
			this->TransType = 3;
		}
	}
	//
	this->Algorithm = params.mapcomputeparams.Algorithm;
	//
	this->LowTailFraction = params.mapcomputeparams.LowTailFraction;
	this->HighTailFraction = params.mapcomputeparams.HighTailFraction;
	this->LowPadFraction = params.mapcomputeparams.LowPadFraction;
	this->HighPadFraction = params.mapcomputeparams.HighPadFraction;
	this->LowStdDerMultiplier = params.mapcomputeparams.LowStdDerMultiplier;
	this->HighStdDerMultiplier = params.mapcomputeparams.HighStdDerMultiplier;
	this->MaxRangeMultiplier = params.mapcomputeparams.MaxRangeMultiplier;
	this->Output1Fraction = params.mapcomputeparams.Output1Fraction;
	this->Output2Fraction = params.mapcomputeparams.Output2Fraction;
	this->OutputRange = params.mapcomputeparams.OutputRange;            //0-full,1-fullinverted,2-customrelative
}



bool PixelMapTool::SetParameters(ParamNamesPixelMap params) {
	this->OutputInverted = params.OutputInverted;
	this->OutputScale = params.OutputScale;
	this->OutputOffset = params.OutputOffset;
	this->DefaultGrayval = params.DefaultGrayval;       //16range图的默认值
	//
	if (params.InputDepth == 0) {
		//输入8grey,只支持8greyto8grey
		this->TransType = 0;
	}
	else if (params.InputDepth == 1) {
		//输入16grey
		if (params.OutputDepth == 0) {
			//16greyto八灰度
			this->TransType = 2;
		}
		else if(params.OutputDepth == 1){
			//16greyto16grey
			this->TransType = 1;
		}
		else {
			//16greyto8grey
			this->TransType = 5;
		}
	}
	else {
		//输入16range
		if (params.OutputDepth == 0) {
			//16rangeto八灰度
			this->TransType = 4;
		}
		else  if (params.OutputDepth == 1) {
			//16rangeto16grey
			this->TransType = 3;
		}
		else {
			//16rangeto8grey
			this->TransType = 6;
		}
	}
	//
	this->Algorithm = params.mapcomputeparams.Algorithm;
	//
	this->LowTailFraction = params.mapcomputeparams.LowTailFraction;
	this->HighTailFraction = params.mapcomputeparams.HighTailFraction;
	this->LowPadFraction = params.mapcomputeparams.LowPadFraction;
	this->HighPadFraction = params.mapcomputeparams.HighPadFraction;
	this->LowStdDerMultiplier = params.mapcomputeparams.LowStdDerMultiplier;
	this->HighStdDerMultiplier = params.mapcomputeparams.HighStdDerMultiplier;
	this->MaxRangeMultiplier = params.mapcomputeparams.MaxRangeMultiplier;
	this->Output1Fraction = params.mapcomputeparams.Output1Fraction;
	this->Output2Fraction = params.mapcomputeparams.Output2Fraction;
	this->OutputRange = params.mapcomputeparams.OutputRange;            //0-full,1-fullinverted,2-customrelative
	return true;
}






////////////////////////////////////////////////////////////////////////【2.计算灰度直方图】
//【1】获取直方图
bool PixelMapTool::GetHistogram(vector<int>& histogramoutput) {
	if (this->ImageInput.type() == CV_8UC1) {
		StandardHistogram_8();
	}
	else {
		StandardHistogram_16();

	}
	if (this->histogram.size() == 256 || this->histogram.size() == 65536) {
		histogramoutput.clear();
		histogramoutput.insert(histogramoutput.end(), this->histogram.begin(), this->histogram.end());
		return true;
	}
	return false;
}




bool PixelMapTool::GetLogHistogram(vector<int>& loghistogramoutput) {
	if (this->ImageInput.type() == CV_8UC1) {
		LogHistogram_8();
	}
	else {
		LogHistogram_16();

	}
	if (this->Loghistogram.size() == 256 || this->Loghistogram.size() == 65536) {
		loghistogramoutput.clear();
		loghistogramoutput.insert(loghistogramoutput.end(), this->Loghistogram.begin(), this->Loghistogram.end());
		return true;
	}
	return false;
}





bool  PixelMapTool::StandardHistogram_8() {

	this->histogram.clear();
	vector<int> tempV(256, 0);
	this->histogram.insert(this->histogram.end(), tempV.begin(), tempV.end());
	//
	if (this->flagMask==1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		for (int r = 0; r < height; r++) {
			uchar* imagemaskdata = this->ImageMaskCut.ptr<uchar>(r);
			uchar* imageinputdata = this->ImageInput.ptr<uchar>(r + this->offsetMaskCut_y);
			for (int c = 0; c < width; c++) {
				if (imagemaskdata[c] != 0) {
					this->histogram[imageinputdata[c + this->offsetMaskCut_x]] += 1;
				}
			}
		}
	}
	else {
		for (int r = 0; r < this->ImageInputHeight; r++) {
			uchar* imageinputdata = this->ImageInput.ptr<uchar>(r );
			for (int c = 0; c < this->ImageInputWidth; c++) {
				this->histogram[imageinputdata[c]] += 1;
			}
		}
	}

	return true;
}

bool  PixelMapTool::StandardHistogram_16() {
	this->histogram.clear();
	vector<int> tempV(65536, 0);
	this->histogram.insert(this->histogram.end(), tempV.begin(), tempV.end());
	//
	if (this->flagMask == 1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		for (int r = 0; r < height; r++) {
			uchar* imagemaskdata = this->ImageMaskCut.ptr<uchar>(r);
			ushort* imageinputdata = this->ImageInput.ptr<ushort>(r + this->offsetMaskCut_y);
			for (int c = 0; c < width; c++) {
				if (imagemaskdata[c] != 0) {
					this->histogram[imageinputdata[c + this->offsetMaskCut_x]] += 1;
				}
			}
		}
	}
	else {
		for (int r = 0; r < this->ImageInputHeight; r++) {
			ushort* imageinputdata = this->ImageInput.ptr<ushort>(r);
			for (int c = 0; c < this->ImageInputWidth; c++) {
				this->histogram[imageinputdata[c]] += 1;
			}
		}
	}
	
	return true;
}



//【2-2】计算对数直方图
bool  PixelMapTool::LogHistogram_8() {
	this->Loghistogram.clear();
	vector<int> tempV(256, 0);
	this->Loghistogram.insert(this->Loghistogram.end(), tempV.begin(), tempV.end());
	//
	if (this->flagMask == 1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		for (int r = 0; r < height; r++) {
			uchar* imagemaskdata = this->ImageMaskCut.ptr<uchar>(r);
			uchar* imageinputdata = this->ImageInput.ptr<uchar>(r + this->offsetMaskCut_y);
			for (int c = 0; c < width; c++) {
				if (imagemaskdata[c] != 0) {
					this->Loghistogram[imageinputdata[ c + this->offsetMaskCut_x]] += 1;
				}
			}
		}
	}
	else {
		for (int r = 0; r < this->ImageInputHeight; r++) {
			uchar* imageinputdata = this->ImageInput.ptr<uchar>(r);
			for (int c = 0; c < this->ImageInputWidth; c++) {
				this->Loghistogram[imageinputdata[c]] += 1;
			}
		}
	}
	//
	for (int i = 0; i < this->Loghistogram.size(); i++) {
		this->Loghistogram[i] = log(1 + this->Loghistogram[i]);
	}
	return true;
}

bool  PixelMapTool::LogHistogram_16() {
	this->Loghistogram.clear();
	vector<int> tempV(65536, 0);
	this->Loghistogram.insert(this->Loghistogram.end(), tempV.begin(), tempV.end());
	//
	if (this->flagMask == 1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		for (int r = 0; r < height; r++) {
			uchar* imagemaskdata = this->ImageMaskCut.ptr<uchar>(r);
			ushort* imageinputdata = this->ImageInput.ptr<ushort>(r + this->offsetMaskCut_y);
			for (int c = 0; c < width; c++) {
				if (imagemaskdata[c] != 0) {
					this->Loghistogram[imageinputdata[c + this->offsetMaskCut_x]] += 1;
				}
			}
		}
	}
	else {
		for (int r = 0; r < this->ImageInputHeight; r++) {
			ushort* imageinputdata = this->ImageInput.ptr<ushort>(r);
			for (int c = 0; c < this->ImageInputWidth; c++) {
				this->Loghistogram[imageinputdata[c]] += 1;
			}
		}
	}
	//
	for (int i = 0; i < this->Loghistogram.size(); i++) {
		this->Loghistogram[i] = log(1 + this->Loghistogram[i]);
	}
	return true;
}






////////////////////////////////////////////////////////////////////////【3.计算基准点】
//【3-1】获取基准点


//线性
void  PixelMapTool::CountLinearBasePoints(int numPts, vector<cv::Point>& MapBasePoints)
{
	if (TransType == 0) {
		CountMapBasePoints_Linear_8to8(numPts);
	}
	else if (TransType == 1 || TransType == 3) {
		CountMapBasePoints_Linear_16to16(numPts);
	}
	else {
		CountMapBasePoints_Linear_16to8(numPts);
	}
	MapBasePoints.clear();
	MapBasePoints.insert(MapBasePoints.end(), this->points_input.begin(), this->points_input.end());
}

//量化
void  PixelMapTool::CountQuantizedBasePoints(int numPts, vector<cv::Point>& MapBasePoints)
{
	if (TransType==0) {
		CountMapBasePoints_Quantification_8to8(numPts);
	}
	else if (TransType == 1 || TransType == 3) {
		CountMapBasePoints_Quantification_16to16(numPts);
	}
	else {
		CountMapBasePoints_Quantification_16to8(numPts);
	}
	MapBasePoints.clear();
	MapBasePoints.insert(MapBasePoints.end(), this->points_input.begin(), this->points_input.end());
}


//计算
bool PixelMapTool::CountMapBasePoints(vector<cv::Point>& MapBasePoints) {
	if (TransType == 0) {
		this->StandardHistogram_8();
	}
	else {
		this->StandardHistogram_16();
	}
	//
	if (TransType == 0) {
		//【1】8to8
		if (this->Algorithm == 0) {
			//[1]MinMax
			CountMapBasePoints_Auto_MinMax_8to8();

		}
		else if (this->Algorithm == 1) {
			//[2]Tails
			CountMapBasePoints_Auto_Tails_8to8(this->LowTailFraction, this->HighTailFraction);

		}
		else if (this->Algorithm == 2) {
			//[3]MeanStdDev
			CountMapBasePoints_Auto_MeanStdDev_8to8(this->LowStdDerMultiplier, this->HighStdDerMultiplier);

		}
		else {
			//[4]TypeRange
			CountMapBasePoints_Auto_TypeRange_8to8();
		}
		AfterCountMapBasePointsAuto_8to8(this->LowPadFraction, this->HighPadFraction,
			this->OutputRange, this->MaxRangeMultiplier,
			this->Output1Fraction, this->Output2Fraction);
	}
	else if(TransType == 1 || TransType == 3) {
		//【2】16to16
		if (this->Algorithm == 0) {
			//[1]MinMax
			CountMapBasePoints_Auto_MinMax_16to16();

		}
		else if (this->Algorithm == 1) {
			//[2]Tails
			CountMapBasePoints_Auto_Tails_16to16(this->LowTailFraction, this->HighTailFraction);

		}
		else if (this->Algorithm == 2) {
			//[3]MeanStdDev
			CountMapBasePoints_Auto_MeanStdDev_16to16(this->LowStdDerMultiplier, this->HighStdDerMultiplier);

		}
		else {
			//[4]TypeRange
			CountMapBasePoints_Auto_TypeRange_16to16();
		}
		//
		AfterCountMapBasePointsAuto_16to16(this->LowPadFraction, this->HighPadFraction,
			this->OutputRange, this->MaxRangeMultiplier,
			this->Output1Fraction, this->Output2Fraction);
	}
	else if(TransType == 5 || TransType == 6){
		//【3】16to8grey
		if (this->Algorithm == 0) {
			//[1]MinMax
			CountMapBasePoints_Auto_MinMax_16to8();

		}
		else if (this->Algorithm == 1) {
			//[2]Tails
			CountMapBasePoints_Auto_Tails_16to8(this->LowTailFraction, this->HighTailFraction);

		}
		else if (this->Algorithm == 2) {
			//[3]MeanStdDev
			CountMapBasePoints_Auto_MeanStdDev_16to8(this->LowStdDerMultiplier, this->HighStdDerMultiplier);

		}
		else {
			//[4]TypeRange
			CountMapBasePoints_Auto_TypeRange_16to8();
		}
		//
		AfterCountMapBasePointsAuto_16to8(this->LowPadFraction, this->HighPadFraction,
			this->OutputRange, this->MaxRangeMultiplier,
			this->Output1Fraction, this->Output2Fraction);
	}
	else {
		//【3】16to8灰度
		if (this->Algorithm == 0) {
			//[1]MinMax
			CountMapBasePoints_Auto_MinMax_16to8grayval();

		}
		else if (this->Algorithm == 1) {
			//[2]Tails
			CountMapBasePoints_Auto_Tails_16to8grayval(this->LowTailFraction, this->HighTailFraction);

		}
		else if (this->Algorithm == 2) {
			//[3]MeanStdDev
			CountMapBasePoints_Auto_MeanStdDev_16to8grayval(this->LowStdDerMultiplier, this->HighStdDerMultiplier);

		}
		else {
			//[4]TypeRange
			CountMapBasePoints_Auto_TypeRange_16to8grayval();
		}
		//
		AfterCountMapBasePointsAuto_16to8(this->LowPadFraction, this->HighPadFraction,
			this->OutputRange, this->MaxRangeMultiplier,
			this->Output1Fraction, this->Output2Fraction);
	}


	MapBasePoints.clear();
	MapBasePoints.insert(MapBasePoints.end(), this->points_input.begin(), this->points_input.end());
	return true;
}




//【3-2】不同模式计算基准点
//【3-2-1】线性
bool PixelMapTool::CountMapBasePoints_Linear_8to8(int pointsnum) {
	if (pointsnum <2 || pointsnum>127) {
		return false;
	}
	//计算间隔
	int interval = 256 / (pointsnum - 1);
	//
	this->points_input.clear();
	for (int i = 0; i < pointsnum;i++) {
		if (i==0) {
			this->points_input.push_back(cv::Point(0,0));
			continue;
		}
		if (i == pointsnum-1) {
			this->points_input.push_back(cv::Point(256, 256));
			continue;
		}
		this->points_input.push_back(cv::Point(interval*i, interval*i));
	}
	return true;
}



bool PixelMapTool::CountMapBasePoints_Linear_16to16(int pointsnum) {
	if (pointsnum < 2 || pointsnum>32767) {
		return false;
	}
	//计算间隔
	int interval = 65536 / (pointsnum - 1);
	//
	this->points_input.clear();
	for (int i = 0; i < pointsnum; i++) {
		if (i == 0) {
			this->points_input.push_back(cv::Point(0, 0));
			continue;
		}
		if (i == pointsnum - 1) {
			this->points_input.push_back(cv::Point(65536, 65536));
			continue;
		}
		this->points_input.push_back(cv::Point(interval*i, interval*i));
	}
	return true;
}



bool PixelMapTool::CountMapBasePoints_Linear_16to8(int pointsnum) {
	if (pointsnum < 2 || pointsnum>32767) {
		return false;
	}
	//计算间隔
	int intervalx = 65536 / (pointsnum - 1);
	int intervaly = 256 / (pointsnum - 1);
	//
	this->points_input.clear();
	for (int i = 0; i < pointsnum; i++) {
		if (i == 0) {
			this->points_input.push_back(cv::Point(0, 0));
			continue;
		}
		if (i == pointsnum - 1) {
			this->points_input.push_back(cv::Point(65536, 256));
			continue;
		}
		this->points_input.push_back(cv::Point(intervalx*i, intervaly*i));
	}
	return true;
}




//【3-2-2】量化
bool PixelMapTool::CountMapBasePoints_Quantification_8to8( int pointsnum) {
	if (pointsnum < 2 || pointsnum>127) {
		return false;
	}
	//计算间隔
	int interval = 256 / (pointsnum);
	int interval___y = 256 / (pointsnum-1);
	//
	this->points_input.clear();
	for (int i = 0; i <= pointsnum; i++) {
		if (i == 0) {
			this->points_input.push_back(cv::Point(0, 0));
			continue;
		}
		if (i == pointsnum) {
			this->points_input.push_back(cv::Point(256, 256));
			continue;
		}
		this->points_input.push_back(cv::Point(interval*i, interval___y*(i-1)));
		this->points_input.push_back(cv::Point(interval*i, interval___y*i));
	}
	return true;
}


bool PixelMapTool::CountMapBasePoints_Quantification_16to16( int pointsnum) {
	if (pointsnum < 2 || pointsnum>32767) {
		return false;
	}
	//计算间隔
	int interval = 65536 / (pointsnum);
	int interval___y = 65536 / (pointsnum - 1);
	//
	this->points_input.clear();
	for (int i = 0; i <= pointsnum; i++) {
		if (i == 0) {
			this->points_input.push_back(cv::Point(0, 0));
			continue;
		}
		if (i == pointsnum) {
			this->points_input.push_back(cv::Point(65536, 65536));
			continue;
		}
		this->points_input.push_back(cv::Point(interval*i, interval___y*(i - 1)));
		this->points_input.push_back(cv::Point(interval*i, interval___y*i));
	}
	return true;
}


bool PixelMapTool::CountMapBasePoints_Quantification_16to8(int pointsnum) {
	if (pointsnum < 2 || pointsnum>32767) {
		return false;
	}
	//计算间隔
	int interval = 65536 / (pointsnum);
	int interval___y = 256 / (pointsnum - 1);
	//
	this->points_input.clear();
	for (int i = 0; i <= pointsnum; i++) {
		if (i == 0) {
			this->points_input.push_back(cv::Point(0, 0));
			continue;
		}
		if (i == pointsnum) {
			this->points_input.push_back(cv::Point(65536, 256));
			continue;
		}
		this->points_input.push_back(cv::Point(interval*i, interval___y*(i - 1)));
		this->points_input.push_back(cv::Point(interval*i, interval___y*i));
	}
	return true;
}






//【3-2-3】自动计算基准点
//计算基准点
bool  PixelMapTool::CountMapBasePoints_Auto_MinMax_8to8( ) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols==0 || this->ImageInput.rows == 0 || this->ImageInput.channels() !=1) {
		return false;
	}
	//计算最小、最大灰度值
	double minVal, maxVal; 
	minMaxLoc(ImageInput, &minVal, &maxVal);
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, maxVal - minVal));
	this->points_input.push_back(cv::Point(256, maxVal - minVal));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_MinMax_16to16() {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算最小、最大灰度值
	double minVal, maxVal;
	minMaxLoc(ImageInput, &minVal, &maxVal);
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, maxVal - minVal));
	this->points_input.push_back(cv::Point(65536, maxVal - minVal));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_MinMax_16to8() {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算最小、最大灰度值
	double minVal, maxVal;
	minMaxLoc(ImageInput, &minVal, &maxVal);
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, int((maxVal - minVal)/256)));
	this->points_input.push_back(cv::Point(65536, int((maxVal - minVal) / 256)));
	//
	return true;
}


bool  PixelMapTool::CountMapBasePoints_Auto_MinMax_16to8grayval() {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算最小、最大灰度值
	double minVal, maxVal;
	minMaxLoc(ImageInput, &minVal, &maxVal);
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(256,int((maxVal - minVal)))));
	this->points_input.push_back(cv::Point(65536, min(256, int((maxVal - minVal)))));
	//
	return true;
}






bool  PixelMapTool::CountMapBasePoints_Auto_Tails_8to8( double LowTail,  double HighTail) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算总像素个数
	int numCount = 0;
	for (int i = 0; i < histogram.size();i++) {
		numCount += histogram[i];
	}
	//
	int minValindex = numCount * LowTail;
	int maxValindex = numCount * (1 - HighTail);
	int minVal = -1;
	int maxVal = -1;
	int index = 0;
	for (int i = 0; i < histogram.size(); i++) {
		index += histogram[i];
		if (minVal == -1 && index>= minValindex) {
			minVal = i;
		}
		if (maxVal == -1 && index >= maxValindex) {
			maxVal = i;
		}
	}
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, maxVal - minVal));
	this->points_input.push_back(cv::Point(256, maxVal - minVal));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_Tails_16to16(  double LowTail, double HighTail) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算总像素个数
	int numCount = 0;
	for (int i = 0; i < histogram.size(); i++) {
		numCount += histogram[i];
	}
	//
	int minValindex = numCount * LowTail;
	int maxValindex = numCount * (1 - HighTail);
	int minVal = -1;
	int maxVal = -1;
	int index = 0;
	for (int i = 0; i < histogram.size(); i++) {
		index += histogram[i];
		if (minVal == -1 && index >= minValindex) {
			minVal = i;
		}
		if (maxVal == -1 && index >= maxValindex) {
			maxVal = i;
		}
	}
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, maxVal - minVal));
	this->points_input.push_back(cv::Point(65536, maxVal - minVal));
	//
	return true;
}


bool  PixelMapTool::CountMapBasePoints_Auto_Tails_16to8(double LowTail, double HighTail) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算总像素个数
	int numCount = 0;
	for (int i = 0; i < histogram.size(); i++) {
		numCount += histogram[i];
	}
	//
	int minValindex = numCount * LowTail;
	int maxValindex = numCount * (1 - HighTail);
	int minVal = -1;
	int maxVal = -1;
	int index = 0;
	for (int i = 0; i < histogram.size(); i++) {
		index += histogram[i];
		if (minVal == -1 && index >= minValindex) {
			minVal = i;
		}
		if (maxVal == -1 && index >= maxValindex) {
			maxVal = i;
		}
	}
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, int((maxVal - minVal)/256)));
	this->points_input.push_back(cv::Point(65536, int((maxVal - minVal) / 256)));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_Tails_16to8grayval(double LowTail, double HighTail) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//计算总像素个数
	int numCount = 0;
	for (int i = 0; i < histogram.size(); i++) {
		numCount += histogram[i];
	}
	//
	int minValindex = numCount * LowTail;
	int maxValindex = numCount * (1 - HighTail);
	int minVal = -1;
	int maxVal = -1;
	int index = 0;
	for (int i = 0; i < histogram.size(); i++) {
		index += histogram[i];
		if (minVal == -1 && index >= minValindex) {
			minVal = i;
		}
		if (maxVal == -1 && index >= maxValindex) {
			maxVal = i;
		}
	}
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(256,int(maxVal - minVal))));
	this->points_input.push_back(cv::Point(65536, min(256, int(maxVal - minVal))));
	//
	return true;
}









bool  PixelMapTool::CountMapBasePoints_Auto_MeanStdDev_8to8( double LowScale, double HighScale) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//
	double mean, std;
	cv::Mat tmp_mean, tmp_std;
	meanStdDev(ImageInput, tmp_mean, tmp_std);
	mean = tmp_mean.at<double>(0, 0);
	std = tmp_std.at<double>(0, 0);
	//
	double minVal, maxVal;
	minVal = max(0, int(mean + LowScale * std));
	maxVal = min(256, int(mean + HighScale * std));
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(int(maxVal),256)));
	this->points_input.push_back(cv::Point(256, min(int(maxVal), 256)));
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_MeanStdDev_16to16(  double LowScale, double HighScale) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//
	double mean, std;
	cv::Mat tmp_mean, tmp_std;
	meanStdDev(ImageInput, tmp_mean, tmp_std);
	mean = tmp_mean.at<double>(0, 0);
	std = tmp_std.at<double>(0, 0);
	//
	double minVal, maxVal;
	minVal = max(0, int(mean + LowScale * std));
	maxVal = min(65536, int(mean + HighScale * std));
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(int(maxVal), 65536)));
	this->points_input.push_back(cv::Point(65536, min(int(maxVal), 65536)));
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_MeanStdDev_16to8(double LowScale, double HighScale) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//
	double mean, std;
	cv::Mat tmp_mean, tmp_std;
	meanStdDev(ImageInput, tmp_mean, tmp_std);
	mean = tmp_mean.at<double>(0, 0);
	std = tmp_std.at<double>(0, 0);
	//
	double minVal, maxVal;
	minVal = max(0, int(mean + LowScale * std));
	maxVal = min(65536, int(mean + HighScale * std));
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(int(maxVal/256), 256)));
	this->points_input.push_back(cv::Point(65536, min(int(maxVal/256), 256)));
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_MeanStdDev_16to8grayval(double LowScale, double HighScale) {
	this->points_input.clear();
	//
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0 || this->ImageInput.channels() != 1) {
		return false;
	}
	//
	double mean, std;
	cv::Mat tmp_mean, tmp_std;
	meanStdDev(ImageInput, tmp_mean, tmp_std);
	mean = tmp_mean.at<double>(0, 0);
	std = tmp_std.at<double>(0, 0);
	//
	double minVal, maxVal;
	minVal = max(0, int(mean + LowScale * std));
	maxVal = min(65536, int(mean + HighScale * std));
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(minVal, 0));
	this->points_input.push_back(cv::Point(maxVal, min(int(maxVal), 256)));
	this->points_input.push_back(cv::Point(65536, min(int(maxVal), 256)));
	return true;
}










bool  PixelMapTool::CountMapBasePoints_Auto_TypeRange_8to8( ) {
	this->points_input.clear();
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(256, 256));
	this->points_input.push_back(cv::Point(256, 256));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_TypeRange_16to16() {
	this->points_input.clear();
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(65536, 65536));
	this->points_input.push_back(cv::Point(65536, 65536));
	//
	return true;
}

bool  PixelMapTool::CountMapBasePoints_Auto_TypeRange_16to8() {
	this->points_input.clear();
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(65536, 256));
	this->points_input.push_back(cv::Point(65536, 256));
	//
	return true;
}


bool  PixelMapTool::CountMapBasePoints_Auto_TypeRange_16to8grayval() {
	this->points_input.clear();
	//
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(0, 0));
	this->points_input.push_back(cv::Point(65536, 256));
	this->points_input.push_back(cv::Point(65536, 256));
	//
	return true;
}









//对算出的基准点统一处理
//LowPadFraction:-0.~    HighPadFraction:0.~
//Output1Fraction:0~1    Output2Fraction:0~1
void  PixelMapTool::AfterCountMapBasePointsAuto_8to8(double LowPadFraction,double HighPadFraction,
	int OuterRange, double MaxRangeMultiplier, double Output1Fraction, double Output2Fraction) {
	if (OuterRange==0) {
		//Full
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs( LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier) + steplow + stephigh, 256);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier) + steplow + stephigh, 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x- steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x+ stephigh),256);
	}
	else if (OuterRange == 1) {
		//FullInverted
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 256);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 256);
		//(3)invert
		this->Invert_8();
	}
	else {
		//Customrelative
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		if (Output1Fraction==0 && Output2Fraction==1) {
			this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 256);
			this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 256);
		}
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 256);
		//(3)Output1Fraction, Output2Fraction
		if (Output1Fraction != 0 || Output2Fraction != 1) {
			this->points_input[0].y = max(int(256 * Output1Fraction), 0);
			this->points_input[1].y = max(int(256 * Output1Fraction), 0);
			this->points_input[2].y = min(int(256 * Output2Fraction), 256);
			this->points_input[3].y = min(int(256 * Output2Fraction), 256);
		}
	}

}


void  PixelMapTool::AfterCountMapBasePointsAuto_16to16(  double LowPadFraction,
	double HighPadFraction, int OuterRange, double MaxRangeMultiplier, double Output1Fraction, double Output2Fraction) {
	if (OuterRange == 0) {
		//Full
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier) + steplow + stephigh, 65536);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier) + steplow + stephigh, 65536);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
	}
	else if (OuterRange == 1) {
		//FullInverted
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 65536);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 65536);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
		//(3)invert
		this->Invert_16();
	}
	else {
		//Customrelative
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		if (Output1Fraction == 0 && Output2Fraction == 1) {
			this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 65536);
			this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 65536);
		}
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
		//(3)Output1Fraction, Output2Fraction
		if (Output1Fraction != 0 || Output2Fraction != 1) {
			this->points_input[0].y = max(int(65536 * Output1Fraction), 0);
			this->points_input[1].y = max(int(65536 * Output1Fraction), 0);
			this->points_input[2].y = min(int(65536 * Output2Fraction), 65536);
			this->points_input[3].y = min(int(65536 * Output2Fraction), 65536);
		}
	}
}


void  PixelMapTool::AfterCountMapBasePointsAuto_16to8(double LowPadFraction,
	double HighPadFraction, int OuterRange, double MaxRangeMultiplier, double Output1Fraction, double Output2Fraction) {

	if (OuterRange == 0) {
		//Full
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier) + steplow + stephigh, 256);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier) + steplow + stephigh, 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
	}
	else if (OuterRange == 1) {
		//FullInverted
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 256);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
		//(3)invert
		this->Invert_8();
	}
	else {
		//Customrelative
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));

		//(1)MaxRangeMultiplier
		if (Output1Fraction == 0 && Output2Fraction == 1) {
			this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 256);
			this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 256);
		}
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x - steplow), 0);
		this->points_input[2].x = min(int(this->points_input[2].x + stephigh), 65536);
		//(3)Output1Fraction, Output2Fraction
		if (Output1Fraction != 0 || Output2Fraction != 1) {
			this->points_input[0].y = max(int(256 * Output1Fraction), 0);
			this->points_input[1].y = max(int(256 * Output1Fraction), 0);
			this->points_input[2].y = min(int(256 * Output2Fraction), 256);
			this->points_input[3].y = min(int(256 * Output2Fraction), 256);
		}
	}

















	if (OuterRange == 0) {
		//Full
		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier), 256);
		this->points_input[3].y = min(int(this->points_input[3].y  *MaxRangeMultiplier), 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x*(1 + LowPadFraction)), 0);
		this->points_input[2].x = min(int(this->points_input[2].x*(1 + HighPadFraction)), 65536);
	}
	else if (OuterRange == 1) {
		//FullInverted
		int steplow = floor(this->points_input[2].y*MaxRangeMultiplier * abs(LowPadFraction));
		int stephigh = floor(this->points_input[2].y*MaxRangeMultiplier * abs(HighPadFraction));
		//(1)MaxRangeMultiplier
		this->points_input[2].y = min(int(this->points_input[2].y*MaxRangeMultiplier + steplow + stephigh), 256);
		this->points_input[3].y = min(int(this->points_input[3].y*MaxRangeMultiplier + steplow + stephigh), 256);
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x*(1 + LowPadFraction)), 0);
		this->points_input[2].x = min(int(this->points_input[2].x*(1 + HighPadFraction)), 65536);
		//(3)invert
		this->Invert_8();
	}
	else {
		//Customrelative
		//(1)MaxRangeMultiplier
		if (Output1Fraction == 0 && Output2Fraction == 1) {
			this->points_input[2].y = min(int(this->points_input[2].y *MaxRangeMultiplier), 256);
			this->points_input[3].y = min(int(this->points_input[3].y *MaxRangeMultiplier), 256);
		}
		//(2)LowPadFraction,HighPadFraction
		this->points_input[1].x = max(int(this->points_input[1].x*(1 + LowPadFraction)), 0);
		this->points_input[2].x = min(int(this->points_input[2].x*(1 + HighPadFraction)), 65536);
		//(3)Output1Fraction, Output2Fraction
		if (Output1Fraction != 0 || Output2Fraction != 1) {
			this->points_input[0].y = max(int(256 * Output1Fraction), 0);
			this->points_input[1].y = max(int(256 * Output1Fraction), 0);
			this->points_input[2].y = min(int(256 * Output2Fraction), 256);
			this->points_input[3].y = min(int(256 * Output2Fraction), 256);
		}
	}

}





////////////////////////////////////////////////////////////////////////【4.执行映射】
//【4-1】

//0: 8greyto8grey, 1.16greyto16grey, 2.16greyto八灰度 3.16rangeto16grey 4.16rangeto八灰度 新增5.16greyto8grey  新增6.16rangeto8grey
bool PixelMapTool::RunPixelMap(vector< cv::Point> pointsinput) {
	if (this->TransType == 0) {
		//8greyto8grey

		SetPoints_8(pointsinput);

		CountMap_8();

		RunPixelMap_8greyto8grey();

		//【是否反转图像】
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				uchar* data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 255 - data[c];
				}
			}
		}
	}
	else if (this->TransType == 1) {
		SetPoints_16(pointsinput);
		CountMap_16();
		//16greyto16grey
		RunPixelMap_16greyto16grey();
		//【是否反转图像】
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				ushort* data = ImageResult.ptr<ushort>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 65535 - data[c];
				}
			}
		}
	}
	else if (this->TransType == 2) {
		SetPoints_16(pointsinput);
		CountMap_16();
		//16greyto灰八度
		RunPixelMap_16greyto8grey();
		//【是否反转图像】
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				uchar* data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 255 - data[c];
				}
			}
		}
	}
	else  if (this->TransType == 3) {
		SetPoints_16(pointsinput);
		CountMap_16();
		//16rangeto16grey
		RunPixelMap_16rangeto16grey();
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				ushort* data = ImageResult.ptr<ushort>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 65535 - data[c];
				}
			}
		}
	}
	else if (this->TransType == 4) {
		SetPoints_16(pointsinput);
		CountMap_16();
		//16rangeto灰八度
		RunPixelMap_16rangeto8grey();
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				uchar* data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 255 - data[c];
				}
			}
		}
	}
	else if (this->TransType == 5) {
		SetPoints_16(pointsinput);
		CountMap_16();
		//16greyto8grey
		RunPixelMap_16greyto8grey();
		//【是否反转图像】
		if (this->OutputInverted == 1) {
			int h = ImageResult.rows;
			int w = ImageResult.cols;
			for (int r = 0; r < h; r++) {
				uchar* data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < w; c++) {
					data[c] = 255 - data[c];
				}
			}
		}
	}
	else if (this->TransType == 6) {
	SetPoints_16(pointsinput);
	CountMap_16();
	//16rangeto8grey
	RunPixelMap_16rangeto8grey();
	if (this->OutputInverted == 1) {
		int h = ImageResult.rows;
		int w = ImageResult.cols;
		for (int r = 0; r < h; r++) {
			uchar* data = ImageResult.ptr<uchar>(r);
			for (int c = 0; c < w; c++) {
				data[c] = 255 - data[c];
			}
		}
	}
	}
	return true;
}



//【4-2】
//[1]设置点
void  PixelMapTool::SetPoints_8(vector< cv::Point> pointsinput) {
	int pointsinputsize = pointsinput.size();
	this->points_input.resize(pointsinputsize);
	//
	for (int i = 0; i < pointsinputsize; i++) {
		points_input[i].x = min(max(pointsinput[i].x, 0), 256);
		points_input[i].y = min(max(pointsinput[i].y, 0), 256);
	}
	return;
}


void  PixelMapTool::SetPoints_16(vector< cv::Point> pointsinput) {
	int pointsinputsize = pointsinput.size();
	this->points_input.resize(pointsinputsize);
	//
	for (int i = 0; i < pointsinputsize; i++) {
		points_input[i].x = min(max(pointsinput[i].x, 0), 65536);
		points_input[i].y = min(max(pointsinput[i].y, 0), 65536);
	}
	return;
}


//[2]根据取点计算映射矩阵
bool PixelMapTool::CountMap_8() {
	////【实现1】
	//this->Map.clear();
	//vector<int> tempV(256, 0);
	//this->Map.insert(this->Map.end(), tempV.begin(), tempV.end());
	////
	//vector<cv::Point> pointsinput;
	//pointsinput.insert(pointsinput.end(), this->points_input.begin(), this->points_input.end());
	////当首尾两点不是0和256时，补齐首尾两点
	//if (pointsinput[0].x!=0) {
	//	pointsinput.insert(pointsinput.begin(), cv::Point(0, pointsinput[0].y));
	//}
	//if (pointsinput[pointsinput.size()-1].x != 256) {
	//	pointsinput.insert(pointsinput.end(), cv::Point(256, pointsinput[pointsinput.size() - 1].y));
	//}
	////计算每两个点之间线段上的映射关系
	//for (int i = 0; i < pointsinput.size() - 1; i++) {
	//	//
	//	if (pointsinput[i + 1].x - pointsinput[i].x == 0) {
	//		continue;
	//	}
	//	//
	//	double k = 1.0*(pointsinput[i + 1].y - pointsinput[i].y) / (pointsinput[i + 1].x - pointsinput[i].x);
	//	for (int j = pointsinput[i].x; j < pointsinput[i + 1].x; j++) {
	//		this->Map[j] = pointsinput[i].y + (j - pointsinput[i].x)*k;
	//	}
	//}


	//【实现2】
	//this->Map = vector<int>(256, 0);
	for (int i = 0; i < 256;i++) {
		this->Map_8[i] = 0;
	}
	//
	vector<cv::Point> pointsinput = this->points_input;
	//当首尾两点不是0和256时，补齐首尾两点
	if (pointsinput.front().x != 0) {
		pointsinput.insert(pointsinput.begin(), cv::Point(0, pointsinput[0].y));
	}
	if (pointsinput.back().x != 256) {
		pointsinput.emplace_back(256, pointsinput.back().y);
	}
	//计算每两个点之间线段上的映射关系
	int startx, starty, endx, endy;
	for (int i = 0; i < pointsinput.size() - 1; i++) {
		//
		startx = pointsinput[i].x;
		starty = pointsinput[i].y;
		endx = pointsinput[i + 1].x;
		endy = pointsinput[i + 1].y;
		//
		if (abs(endx - startx) < 1e-6) {
			continue;
		}
		//
		float k = 1.0*(endy - starty) / (endx - startx);
		for (int j = startx; j < endx; j++) {
			this->Map_8[j] = starty + (j - startx)*k;
		}
	}
	return true;
}


bool PixelMapTool::CountMap_16( ) {
	////【实现1】
	//this->Map.clear();
	//vector<int> tempV(65536, 0);
	//this->Map.insert(this->Map.end(), tempV.begin(), tempV.end());
	////
	//vector<cv::Point> pointsinput;
	//pointsinput.insert(pointsinput.end(), this->points_input.begin(), this->points_input.end());
	////当首尾两点不是0和256时，补齐首尾两点
	//if (pointsinput[0].x != 0) {
	//	pointsinput.insert(pointsinput.begin(), cv::Point(0, pointsinput[0].y));
	//}
	//if (pointsinput[pointsinput.size() - 1].x != 65536) {
	//	pointsinput.insert(pointsinput.end(), cv::Point(65536, pointsinput[pointsinput.size() - 1].y));
	//}
	////计算每两个点之间线段上的映射关系
	//for (int i = 0; i < pointsinput.size() - 1; i++) {
	//	//
	//	if (pointsinput[i + 1].x - pointsinput[i].x == 0) {
	//		continue;
	//	}
	//	//
	//	double k = 1.0*(pointsinput[i + 1].y - pointsinput[i].y) / (pointsinput[i + 1].x - pointsinput[i].x);
	//	for (int j = pointsinput[i].x; j < pointsinput[i + 1].x; j++) {
	//		this->Map[j] = pointsinput[i].y + (j - pointsinput[i].x)*k;
	//	}
	//}


	//【实现2】
	for (int i = 0; i < 65536; i++) {
		this->Map_16[i] = 0;
	}
	//
	vector<cv::Point> pointsinput = this->points_input;
	//当首尾两点不是0和256时，补齐首尾两点
	if (pointsinput[0].x != 0) {
		pointsinput.insert(pointsinput.begin(), cv::Point(0, pointsinput[0].y));
	}
	if (pointsinput[pointsinput.size() - 1].x != 65536) {
		pointsinput.emplace_back(65536, pointsinput[pointsinput.size() - 1].y);
	}

	//计算每两个点之间线段上的映射关系
	int startx, starty, endx, endy;
	for (int i = 0; i < pointsinput.size() - 1; i++) {
		//
		startx = pointsinput[i].x;
		starty = pointsinput[i].y;
		endx = pointsinput[i + 1].x;
		endy = pointsinput[i + 1].y;
		//
		if (abs(endx - startx) < 1e-6) {
			continue;
		}
		//
		float k = 1.0*(endy - starty) / (endx - startx);
		for (int j = startx; j < endx; j++) {
			this->Map_16[j] = starty + (j - startx)*k;
		}
	}
	return true;
}


//[3]取点取反
void PixelMapTool::Invert_8( ) {
	for (int i = 0; i < this->points_input.size();i++) {
		if (this->points_input[i].y>256) {
			this->points_input[i].y = 256;
		}
		if (this->points_input[i].y <0) {
			this->points_input[i].y = 0;
		}
		this->points_input[i].y = 256 - this->points_input[i].y;
	}
	//
	return ;
}


void PixelMapTool::Invert_16( ) {
	for (int i = 0; i < this->points_input.size(); i++) {
		if (this->points_input[i].y > 65536) {
			this->points_input[i].y = 65536;
		}
		if (points_input[i].y < 0) {
			points_input[i].y = 0;
		}
		points_input[i].y = 65536 - points_input[i].y;
	}
	//
	return;
}



//[4]已知映射矩阵做图像灰度映射
//【8grayto8gray】
bool PixelMapTool::RunPixelMap_8greyto8grey( ) {
	for (int i = 0; i < 256;i++) {
		this->Map_8[i] = min(max(int(this->Map_8[i] * this->OutputScale + this->OutputOffset), 0), 255);
	}
	//
	if (this->flagMask==1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		ImageResult = cv::Mat(height, width, CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				uchar* ImageInput_data = this->ImageInput.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				uchar* ImageMask_data = this->ImageMaskCut.ptr<uchar>(r);
				uchar* ImageResult_data = this->ImageResult.ptr<uchar>(r);
				//
				for (int c = 0; c < width; c++) {
					if (ImageMask_data[c] != 0) {
						ImageResult_data[c] = this->Map_8[ImageInput_data[c]];
					}
					else {
						ImageResult_data[c] = 0;
					}
				}
			}
			return true;
		}
	}
	else {
		int height =this->ImageInputHeight;
		int width = this->ImageInputWidth;
		ImageResult = cv::Mat(height,width, CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				uchar* ImageInput_data = this->ImageInput.ptr<uchar>(r);
				uchar* ImageResult_data = this->ImageResult.ptr<uchar>(r);
				//
				for (int c = 0; c < width; c++) {
					ImageResult_data[c] = this->Map_8[ImageInput_data[c]];

				}
			}
			return true;
		}
	}
	
	return false;
}



//【16grayto16gray】
bool PixelMapTool::RunPixelMap_16greyto16grey( ) {
	for (int i = 0; i < 65536; i++) {
		this->Map_16[i] = min(max(int(this->Map_16[i] * this->OutputScale + this->OutputOffset), 0), 65535);
	}
	//
	if (this->flagMask == 1) {
		//
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		ImageResult = cv::Mat(height,width, CV_16UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				uchar* ImageMask_data = this->ImageMaskCut.ptr<uchar>(r);
				ushort* ImageResult_data = ImageResult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					if (ImageMask_data[c] != 0) {
						ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
					}
					else {
						ImageResult_data[c] = 0;
					}

				}
			}
			return true;
		}
	}
	else {
		//
		int height = this->ImageInputHeight;
		int width = this->ImageInputWidth;
		ImageResult = cv::Mat(height, width, CV_16UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r);
				ushort* ImageResult_data = ImageResult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
				}
			}
			return true;
		}
	}
	
	return false;
}




//【16grayto8gray】
bool PixelMapTool::RunPixelMap_16greyto8grey() {
	for (int i = 0; i < 65536; i++) {
		this->Map_16[i] = min(max(int(this->Map_16[i] * this->OutputScale + this->OutputOffset), 0), 255);
	}
	//
	if (this->flagMask == 1) {
		//
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		ImageResult = cv::Mat(height, width, CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				uchar* ImageMask_data = this->ImageMaskCut.ptr<uchar>(r);
				uchar* ImageResult_data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (this->ImageMaskCut.at<uchar>(r, c) != 0) {
						ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
					}
					else {
						ImageResult_data[c] = 0;
					}

				}
			}
			return true;
		}
	}
	else {
		int height = this->ImageInputHeight;
		int width = this->ImageInputWidth;
		ImageResult = cv::Mat(height, width, CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r);
				uchar* ImageResult_data = ImageResult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
				}
			}
			return true;
		}
	}
	return false;
}






//【16rangeto16grey】
bool PixelMapTool::RunPixelMap_16rangeto16grey() {
	for (int i = 0; i < 65536; i++) {
		this->Map_16[i] = min(max(int(this->Map_16[i] * this->OutputScale + this->OutputOffset), 0), 65535);
	}
	//
	if (this->ImageRange_16.size()!= this->ImageInput.size()) {
		return false;
	}
	//
	if (this->flagMask == 1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		ImageResult = cv::Mat(this->ImageMaskCut.size(), CV_16UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				uchar* ImageMask_data = this->ImageMaskCut.ptr<uchar>(r);
				ushort* ImageResult_data = ImageResult.ptr<ushort>(r);
				//
				uchar* ImageRange_data = this->ImageRange_16.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				for (int c = 0; c < width; c++) {
					if (ImageMask_data[c] != 0) {
						if (ImageRange_data[c] == 0) {
							ImageResult_data[c] = this->DefaultGrayval;
						}
						else {
							ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
						}
					}
					else {
						ImageResult_data[c] = 0;
					}
				}
			}
			return true;
		}
	}
	else {
		int height = this->ImageInputHeight;
		int width = this->ImageInputWidth;
		ImageResult = cv::Mat(this->ImageInput.size(), CV_16UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r);
				ushort* ImageResult_data = ImageResult.ptr<ushort>(r);
				//
				uchar* ImageRange_data = this->ImageRange_16.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (ImageRange_data[c] == 0) {
						ImageResult_data[c] = this->DefaultGrayval;
					}
					else {
						ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
					}
				}
			}
			return true;
		}
	}
	//
	return false;
}





//【16rangeto8grey】
bool PixelMapTool::RunPixelMap_16rangeto8grey() {
	for (int i = 0; i < 65536; i++) {
		this->Map_16[i] = min(max(int(this->Map_16[i] * this->OutputScale + this->OutputOffset), 0), 255);
	}
	//
	if (this->ImageRange_16.size() != this->ImageInput.size()) {
		return false;
	}
	//
	if (this->flagMask == 1) {
		int height = this->ImageMaskCut.rows;
		int width = this->ImageMaskCut.cols;
		ImageResult = cv::Mat(this->ImageMaskCut.size(), CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				uchar* ImageMask_data = this->ImageMaskCut.ptr<uchar>(r);
				uchar* ImageResult_data = ImageResult.ptr<uchar>(r);
				//
				uchar* ImageRange_data = this->ImageRange_16.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
				for (int c = 0; c < width; c++) {
					if (ImageMask_data[c] != 0) {
						if (ImageRange_data[c ] == 0) {
							ImageResult_data[c] = this->DefaultGrayval;
						}
						else {
							ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
						}
					}
					else {
						ImageResult_data[c] = 0;
					}
				}
			}
			return true;
		}
	}
	else {
		int height = this->ImageInputHeight;
		int width = this->ImageInputWidth;
		ImageResult = cv::Mat(this->ImageInput.size(), CV_8UC1);
		//
		if (ImageInput.channels() == 1) {
			for (int r = 0; r < height; r++) {
				ushort* ImageInput_data = ImageInput.ptr<ushort>(r);
				uchar* ImageResult_data = ImageResult.ptr<uchar>(r);
				//
				uchar* ImageRange_data = this->ImageRange_16.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (ImageRange_data[c ] == 0) {
						ImageResult_data[c] = this->DefaultGrayval;
					}
					else {
						ImageResult_data[c] = this->Map_16[ImageInput_data[c]];
					}
				}
			}
			return true;
		}
	}

	return false;
}
