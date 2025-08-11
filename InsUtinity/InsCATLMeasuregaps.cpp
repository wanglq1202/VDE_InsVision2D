#include"pch.h"
#include"InsCATLMeasuregaps.h"





int InsMeasureGaps::TM_ClearComponentLessThanSpecificSize_(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return 0;
	if ((Width <= 0) || (Height <= 0))							return 0;
	if (Channel != 1)											return 0;
	int Status = 1;

	if (Dest != Src)
		memcpy(Dest, Src, Height * Stride * sizeof(unsigned char));
	if ((Amount == 0) || (Amount == 1))		//	无需处理的
	{
		Status = 1;
	}
	else
	{
		int StartPos = 0, EndPos = 0;
		unsigned short *GrowQueueX = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned short *GrowQueueY = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned char *MagicFlag = (unsigned char *)calloc(Height * Stride, sizeof(unsigned char));
		if ((GrowQueueX == NULL) || (GrowQueueY == NULL) || (MagicFlag == NULL))
		{
			Status = 0;
			//
			if (GrowQueueX != NULL)	std::free(GrowQueueX);
			if (GrowQueueY != NULL)std::free(GrowQueueY);
			if (MagicFlag != NULL)	std::free(MagicFlag);
		}
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePS = Src + Y * Stride;
			unsigned char *LinePM = MagicFlag + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				//	是个特征点，而且这个点之前还没有被处理过
				if ((LinePS[X] == 255) && (LinePM[X] == 0))
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					//	标记这个点被处理过了
					LinePM[X] = 1;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];			//	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int Left = CurrentX - 1, Right = CurrentX + 1;	//	8邻域象素的坐标
						int Top = CurrentY - 1, Bottom = CurrentY + 1;
						if (Top >= 0)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Top * Stride + Left;			//	左上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;					//	这一点处理过了，这个算法其实就是区域生长非递归程序的变异
								}
							}
							int Index = Top * Stride + CurrentX;			//	上
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Top;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Top * Stride + Right;			//	右上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;
								}
							}
						}

						if (Left >= 0)										//	左
						{
							int Index = CurrentY * Stride + Left;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Left;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Right < Width)									//	右
						{
							int Index = CurrentY * Stride + Right;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Right;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Bottom < Height)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Bottom * Stride + Left;				//	左下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
							int Index = Bottom * Stride + CurrentX;				//	下
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Bottom;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Bottom * Stride + Right;			//	右下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
						}
						StartPos++;
					}
					//	EndPos表示的就是连续的特征点数量，如果小于设定的值，则把这些特征点赋值为非特征点
					if (EndPos <= Amount)
					{
						for (int K = 0; K <= EndPos; K++)
						{
							Dest[GrowQueueY[K] * Stride + GrowQueueX[K]] = 0;
						}
					}
				}
			}
		}
		//FreeMemroy:
		if (GrowQueueX != NULL)	std::free(GrowQueueX);
		if (GrowQueueY != NULL)	std::free(GrowQueueY);
		if (MagicFlag != NULL)	std::free(MagicFlag);
	}
	return Status;
}

cv::Rect computeBoundingRect(const std::vector<cv::Rect>& rects) {
	if (rects.empty()) return cv::Rect();

	int min_x = rects[0].x;
	int min_y = rects[0].y;
	int max_x = rects[0].x + rects[0].width;
	int max_y = rects[0].y + rects[0].height;

	for (size_t i = 1; i < rects.size(); ++i) {
		min_x =  min(min_x, rects[i].x);
		min_y =  min(min_y, rects[i].y);
		max_x =  max(max_x, rects[i].x + rects[i].width);
		max_y =  max(max_y, rects[i].y + rects[i].height);
	}

	return cv::Rect(min_x, min_y, max_x - min_x, max_y - min_y);
}

bool InsMeasureGaps::LocateGapregions(cv::Mat& inputimage, int thresh, int unionsize, int areathre, int Ifcountleft, int Ifcountright, vector<cv::Mat>& outputimages, vector<cv::Rect>& outputrois) {
	outputimages.clear();
	outputrois.clear();
	//
	cv::Mat image = inputimage;
	int height = image.rows;
	int width = image.cols;
	if (height==0 || width==0) {
		return false;
	}
	//
	cv::Mat imagethresh_dark;
	cv::threshold(image, imagethresh_dark, thresh, 255, cv::THRESH_BINARY_INV);
	cv::Mat element = cv::getStructuringElement(0, cv::Size(unionsize, unionsize), cv::Point());
	cv::dilate(imagethresh_dark, imagethresh_dark, element);
	TM_ClearComponentLessThanSpecificSize_(imagethresh_dark.data, imagethresh_dark.data, imagethresh_dark.cols,
		imagethresh_dark.rows, imagethresh_dark.step, areathre);
	//
	vector<vector<cv::Point>> contourout;
	cv::findContours(imagethresh_dark, contourout, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	//
	vector<cv::Rect> roiselect;
	for (int i = 0; i < contourout.size(); i++) {
		cv::Rect b_rect = cv::boundingRect(contourout[i]);
		if (b_rect.width > width*0.1 && b_rect.height > height*0.3) {
			roiselect.push_back(b_rect);
		}
	}
	//
	vector<cv::Rect>  leftrois;
	vector<cv::Rect>  rightrois;
	for (int i = 0; i < roiselect.size(); i++) {
		//
		//判断是处理右边还是左边
		if (abs(roiselect[i].x - 0) < abs(width - (roiselect[i].x + roiselect[i].width))) {
			//左边
			leftrois.push_back(roiselect[i]);
		}
		else {
			//右边
			rightrois.push_back(roiselect[i]);
		}
	}
	//
	if (Ifcountleft!=0) {
		//计算leftrois的最小外接矩形
		cv::Mat imagecut(image.size(), image.type(), cv::Scalar(255));
		cv::Rect LeftROI = computeBoundingRect(leftrois);
		//
		if (LeftROI.width > 0 && LeftROI.height > 0) {
			image(LeftROI).copyTo(imagecut(LeftROI));
			outputimages.push_back(imagecut);
			outputrois.push_back(LeftROI);
		}
		else {

			outputimages.push_back(cv::Mat());
			outputrois.push_back(cv::Rect());
		}
	}
	else {
		outputimages.push_back(cv::Mat());
		outputrois.push_back(cv::Rect());
	}
	//
	if (Ifcountright != 0) {
		//计算leftrois的最小外接矩形
		cv::Mat imagecut(image.size(), image.type(), cv::Scalar(255));
		cv::Rect RightROI = computeBoundingRect(rightrois);
		if (RightROI.width>0 && RightROI.height>0) {

			image(RightROI).copyTo(imagecut(RightROI));
			outputimages.push_back(imagecut);
			outputrois.push_back(RightROI);
		}
		else {

			outputimages.push_back(cv::Mat());
			outputrois.push_back(cv::Rect());
		}
		//
	}
	else {
		outputimages.push_back(cv::Mat());
		outputrois.push_back(cv::Rect());
	}
	//
	return true;
}