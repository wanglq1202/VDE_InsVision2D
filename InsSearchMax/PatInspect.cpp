#include"pch.h"
#include"PatInspect.h"

PatInspect::PatInspect() {
	this->SobelScale = 0;
	this->SobelOffset = 0;
	this->ThresholdScale = 1.0;
	this->ThresholdOffset = 0;
	this->Interpolation_type = 0;
	//
	this->NormalizeType = 0;
}


void PatInspect::SetParameter_Train(ParamNamesPatInspect_Train params) {
	this->SobelScale = params.SobelScale_Train;
	this->SobelOffset = params.SobelOffset_Train;
	//
	this->ThresholdScale = params.ThresholdScale_Train;
	this->ThresholdOffset = params.ThresholdOffset_Train;
	//
	this->Interpolation_type = params.Interpolation_type_Train;
}




void  PatInspect::SetParameter_Run(ParamNamesPatInspect_Run params) {
	this->NormalizeType = params.NormalizeType_Run;
	//
	this->tailpercentlow_MatchTails = params.tailpercentlow_MatchTails_Run;
	this->tailpercenthigh_MatchTails = params.tailpercenthigh_MatchTails_Run;
	this->kernalheight_LocalCorrection = params.kernalheight_LocalCorrection_Run;
	this->kernalwidth_LocalCorrection = params.kernalwidth_LocalCorrection_Run;
	//
	this->IfCount_DifferenceImageAbsolute = params.IfCount_DifferenceImageAbsolute_Run;
	this->IfCount_DifferenceImageBrighter = params.IfCount_DifferenceImageBrighter_Run;
	this->IfCount_DifferenceImageDarker = params.IfCount_DifferenceImageDarker_Run;
	this->IfCount_DifferenceImageRawAbsolute = params.IfCount_DifferenceImageRawAbsolute_Run;
	this->IfCount_DifferenceImageRawBrighter = params.IfCount_DifferenceImageRawBrighter_Run;
	this->IfCount_DifferenceImageRawDarker = params.IfCount_DifferenceImageRawDarker_Run;
}



void  PatInspect::MapRectangleAffine(InsRectangleAffine inputrectangleAffine, InsRectangleAffine& outputRectangleAffine,
	double scaling_pose, double aspect_pose, double rotation_pose, double skew_pose, double translationX_pose, double translationY_pose) {
	//[1]提取inputrectangleAffine信息
	double cx = inputrectangleAffine.center.x;
	double cy = inputrectangleAffine.center.y;
	double xlen = inputrectangleAffine.width;
	double ylen = inputrectangleAffine.height;
	double rotation = inputrectangleAffine.angle;
	double skew = inputrectangleAffine.angleslant;
	//[2]获取inputrectangleAffine表示的变换矩阵m1
	double scaling_rectaffine = 1;
	double aspect_rectaffine = 1;
	double rotation_rectaffine = inputrectangleAffine.angle;
	double skew_rectaffine = inputrectangleAffine.angleslant;
	double translationX_rectaffine = 0;
	double translationY_rectaffine = 0;
	//
	double _scaling_rectaffine = scaling_rectaffine;
	double _scalingX_rectaffine = _scaling_rectaffine;
	double _aspect_rectaffine = aspect_rectaffine;
	double _scalingY_rectaffine = _scaling_rectaffine * _aspect_rectaffine;
	double _rotation_rectaffine = rotation_rectaffine;
	double _rotationX_rectaffine = _rotation_rectaffine;
	double _skew_rectaffine = skew_rectaffine;
	double _rotationY_rectaffine = _rotation_rectaffine + _skew_rectaffine;
	double _translationX_rectaffine = translationX_rectaffine;
	double _translationY_rectaffine = translationY_rectaffine;
	//
	Matrix<double, 2, 2> m1;
	m1(0, 0) = (_scalingX_rectaffine * cos(_rotationX_rectaffine));
	m1(0, 1) = (-_scalingX_rectaffine * _aspect_rectaffine * sin(_rotationX_rectaffine + _skew_rectaffine));
	m1(1, 0) = (_scalingX_rectaffine * sin(_rotationX_rectaffine));
	m1(1, 1) = (_scalingX_rectaffine * _aspect_rectaffine * cos(_rotationX_rectaffine + _skew_rectaffine));
	//[3]获取inputrectangleAffine表示的变换矩阵m2
	double _scaling_pose = scaling_pose;
	double _scalingX_pose = _scaling_pose;
	double _aspect_pose = aspect_pose;
	double _scalingY_pose = _scaling_pose * _aspect_pose;
	double _rotation_pose = rotation_pose;
	double _rotationX_pose = _rotation_pose;
	double _skew_pose = skew_pose;
	double _rotationY_pose = _rotation_pose + _skew_pose;
	double _translationX_pose = translationX_pose;
	double _translationY_pose = translationY_pose;
	//
	Matrix<double, 2, 2> m2;
	m2(0, 0) = (_scalingX_pose * cos(_rotationX_pose));
	m2(0, 1) = (-_scalingX_pose * _aspect_pose * sin(_rotationX_pose + _skew_pose));
	m2(1, 0) = (_scalingX_pose * sin(_rotationX_pose));
	m2(1, 1) = (_scalingX_pose * _aspect_pose * cos(_rotationX_pose + _skew_pose));
	//[4]
	Matrix<double, 2, 2> mm = m2 * m1;
	double rotx = atan2(mm(1, 0), mm(0, 0));
	double roty = atan2(-mm(0, 1), mm(1, 1));
	skew = roty - rotx;
	//
	Matrix<double, 2, 1> _vx;
	_vx(0, 0) = xlen;
	_vx(1, 0) = 0;
	Matrix<double, 2, 1> _vy;
	_vy(0, 0) = 0;
	_vy(1, 0) = ylen;
	//
	Matrix<double, 2, 1> _x = mm * _vx;
	Matrix<double, 2, 1> _y = mm * _vy;
	xlen = sqrt(_x(0, 0) * _x(0, 0) + _x(1, 0) * _x(1, 0));
	ylen = sqrt(_y(0, 0) * _y(0, 0) + _y(1, 0) * _y(1, 0));
	//
	double ncx, ncy;
	ncx = m2(0, 0) * cx + m2(0, 1) * cy + _translationX_pose;
	ncy = m2(1, 0) * cx + m2(1, 1) * cy + _translationY_pose;
	//
	outputRectangleAffine = InsRectangleAffine(ncx, ncy, xlen, ylen, rotx, skew);
	//
	return;
}



/*
ROIMode：
0：Boundingbox模式(注意：cog里面有三种模式，其中boundingboxajustmask模式以掩膜图+矩形roi形式给出，类似pmalign)
1：Affinetransform模式

注意：TrainNewPattern时，Affinetransform模式ROI不允许出界，boundingbox模式截断图像内的boundingbox
注意：TrainNewPattern时，roi不做变换，pose作为pmalign中的坐标原点的角色
*/
bool PatInspect::TrainNewPattern(cv::Mat& ImageTrain, cv::Mat& ImageMask, ccInsAffinedRect ROI,int ROIMode) {
	//【0】
	this->TrainROI = cv::Rect();
	//
	if (ImageTrain.rows==0 || ImageTrain.cols==0 || ImageTrain.type()!=CV_8UC1 ||
		ImageMask.rows!= ImageTrain.rows || ImageMask.cols != ImageTrain.cols || ImageMask.type() != CV_8UC1) {
		return false;
	}
	int height = ImageTrain.rows;
	int width = ImageTrain.cols;
	//【1】判断ROI是否越界
	vector<cv::Point2f>  pointsroi = ComputeVertices(ROI);
	if (ROIMode==0) {
		//四个顶点全部越界返回false
		int flag = 0;
		for (int i = 0; i < pointsroi.size();i++) {
			if (pointsroi[i].x >= 0 && pointsroi[i].x<width &&
				pointsroi[i].y >= 0 && pointsroi[i].y < height) {
				flag = 1;
				break;
			}
		}
		if (flag==0) {
			return false;
		}
	}
	else if (ROIMode == 1) {
		//只要有一个顶点越界返回false
		int flag = 0;
		for (int i = 0; i < pointsroi.size(); i++) {
			if (pointsroi[i].x < 0 || pointsroi[i].x >= width ||
				pointsroi[i].y < 0 || pointsroi[i].y >= height) {
				break;
			}
		}
		if (flag == 0) {
			return false;
		}
	}
	//【2】对ImageTrain和ImageMask的ROIpose区域进行抠图
	//boundingbox模式下的越界处理
	ccInsAffinedRect ROI_inside = ROI;
	this->TrainROI = cv::Rect(0,0, ROI.SideXLength, ROI.SideYLength);
	if (ROIMode == 0) {
		cv::Rect2d roi_(ROI.CenterX- 0.5*ROI.SideXLength, ROI.CenterY - 0.5*ROI.SideYLength, ROI.SideXLength, ROI.SideYLength);
		cv::Rect2d imagerange(0,0,width,height);
		cv::Rect2d intersection = roi_ & imagerange;
		//
		this->TrainROI = cv::Rect(intersection.x- roi_.x, intersection.y - roi_.y, intersection.width, intersection.height);
		//
		ROI_inside.CenterX = intersection.x + 0.5*intersection.width;
		ROI_inside.CenterY = intersection.y + 0.5*intersection.height;
		ROI_inside.SideXLength = intersection.width;
		ROI_inside.SideYLength = intersection.width;
		ROI_inside.Rotation = 0;
		ROI_inside.Skew = 0;
	}
	//ImageTrain抠图
	cv::Mat temp;
	AffineTransform_SSE(ImageTrain, this->TrainImage_0, temp, ROI_inside, 1.0, 1.0, 1, 0, 2, 0);
	//ImageMask抠图
	AffineTransform_SSE(ImageMask, this->TrainMaskImage_0, temp, ROI_inside, 1.0, 1.0, 1, 0, 2, 0);
	//计算Mat_TrainROI
	AffineTransform_SSE(ImageTrain, temp, this->Mat_TrainROI, ROI, 1.0, 1.0, 1, 1, 1, 0);
	//【3】TrainedPatternImage
	this->TrainedPatternImage = this->TrainImage_0.clone();
	//【4】TrainedThresholdImage
	this->TrainedThresholdImage = cv::Mat(this->TrainedPatternImage.size(), CV_8UC1, cv::Scalar(0));
	IM_SobelTable_Gray_sqrt_SSE(this->TrainImage_0.data, this->TrainMaskImage_0.data, this->TrainedThresholdImage.data, this->TrainImage_0.cols, this->TrainImage_0.rows, this->TrainImage_0.step);
	//
	cv::addWeighted(this->TrainedThresholdImage, this->SobelScale, this->TrainedThresholdImage, 0, this->SobelOffset, this->TrainedThresholdImage);
	//
	return true;
}



/*
注意：pose中应该是不允许缩放和skew的，线性变换才能保证不改变trainroi的形状
*/
bool PatInspect::TrainAddPattern(cv::Mat& ImageTrain, PosePatInspect pose, int DoneNums, ccInsAffinedRect ROI, int ROIMode) {
	//【1】对ROI做基于pose的变换
	InsRectangleAffine ROIpose;
	MapRectangleAffine(InsRectangleAffine(ROI.CenterX, ROI.CenterY, ROI.SideXLength, ROI.SideYLength, ROI.Rotation, ROI.Skew),
		ROIpose, pose.scaling_pose, pose.aspect_pose, pose.rotation_pose, pose.skew_pose, pose.translationX_pose, pose.translationY_pose);
	//
	ccInsAffinedRect ccROIpose = { ROIpose .center.x,ROIpose.center.y,ROIpose.width,ROIpose .height,ROIpose .angle,ROIpose .angleslant};
	//【2】判断ROIpose是否越界
	cv::Mat ImageTrain_cut;
    cv::Mat ImageTrain_cut_mask;
	AffineTransform_SSE(ImageTrain, ImageTrain_cut, ImageTrain_cut_mask, ccROIpose, 1.0, 1.0, 1, 1, 1, 0);
	//判断是否越界
	{
		for (int r = 0; r < this->Mat_TrainROI.rows; r++) {
			for (int c = 0; c < this->Mat_TrainROI.cols; c++) {
				if (this->Mat_TrainROI.at<uchar>(r, c) != 0 && ImageTrain_cut_mask.at<uchar>(r, c) == 0) {
					//存在越界
					return false;
				}
			}
		}
	}
	//【3】获取当前的训练小图
	cv::Mat trainimage_ = ImageTrain_cut(this->TrainROI).clone();
	//【4】计算TrainedPatternImage(与之前图的综合均值)和TrainedThresholdImage(与之前图的综合平方差)
	if (DoneNums == 1) {
		//计算this->TrainImage_0和trainimage_的均值图和标准差图
		for (int r = 0; r < trainimage_.rows; r++) {
			for (int c = 0; c < trainimage_.cols; c++) {
				float val1 = this->TrainedPatternImage.at<uchar>(r, c);
				float val2 = this->TrainImage_0.at<uchar>(r, c);
				//
				float mean = (val1 + val2) / 2.0f;
				float var = ((val1 - mean) * (val1 - mean) + (val2 - mean) * (val2 - mean)) / 2.0f;
				float stddev = std::sqrt(var);
				//[1]均值
				this->TrainedPatternImage.at<uchar>(r, c) = mean;
				//[2]标准差
				this->TrainedThresholdImage.at<uchar>(r, c) = stddev;
			}
		}
	}
	else {
		for (int r = 0; r < trainimage_.rows; r++) {
			for (int c = 0; c < trainimage_.cols; c++) {
				float x_new = trainimage_.at<uchar>(r, c);
				float mean_old = this->TrainedPatternImage.at<uchar>(r, c);
				float stddev_old = this->TrainedThresholdImage.at<uchar>(r, c);
				// 计算之前的平方差和 M2 = stddev^2 * n
				float M2_old = stddev_old * stddev_old * DoneNums;
				// 计算新的均值
				float mean_new = mean_old + (x_new - mean_old) / (DoneNums + 1);
				// 计算新的平方差和
				float delta2 = x_new - mean_new;
				float M2_new = M2_old + (x_new - mean_old) * delta2;
				// 计算新的标准差（总体标准差）
				float stddev_new = sqrt(M2_new / (DoneNums + 1));
				// 更新均值和标准差图
				this->TrainedPatternImage.at<uchar>(r, c) = min(255.0f,max(0.0f,mean_new));
				this->TrainedThresholdImage.at<uchar>(r, c) = min(255.0f, max(0.0f, stddev_new));
			}
		}
	}
	//
	cv::addWeighted(this->TrainedThresholdImage, this->SobelScale, this->TrainedThresholdImage, 0, this->SobelOffset, this->TrainedThresholdImage);
	return true;
}




void PatInspect::ClearPattern() {
	this->TrainROI = cv::Rect();
	//
	this->TrainImage_0 = cv::Mat();
	this->TrainMaskImage_0 = cv::Mat();
	//
	this->TrainedPatternImage = cv::Mat();
	this->TrainedThresholdImage = cv::Mat();
	//
	this->MatchImage = cv::Mat();
	//
	this->DifferenceImageAbsolute = cv::Mat();
	this->DifferenceImageBrighter = cv::Mat();
	this->DifferenceImageDarker = cv::Mat();
	this->DifferenceImageRawAbsolute = cv::Mat();
	this->DifferenceImageRawBrighter = cv::Mat();
	this->DifferenceImageRawDarker = cv::Mat();
}



/*
注意：pose中应该是不允许缩放和skew的，线性变换才能保证不改变trainroi的形状
注意：越界部分标记清楚返回mask，运行结果正常出
*/
bool PatInspect::RunMatch(cv::Mat& ImageRun, PosePatInspect pose,ccInsAffinedRect ROI, int ROIMode) {
	//【1】对ROI做基于pose的变换
	InsRectangleAffine ROIpose;
	MapRectangleAffine(InsRectangleAffine(ROI.CenterX, ROI.CenterY, ROI.SideXLength, ROI.SideYLength, ROI.Rotation, ROI.Skew),
		ROIpose, pose.scaling_pose, pose.aspect_pose, pose.rotation_pose, pose.skew_pose, pose.translationX_pose, pose.translationY_pose);
	//
	ccInsAffinedRect ccROIpose = { ROIpose.center.x,ROIpose.center.y,ROIpose.width,ROIpose.height,ROIpose.angle,ROIpose.angleslant };
	//【2】判断ROIpose是否越界
	cv::Mat ImageRun_cut;
	cv::Mat ImageRun_cut_mask;
	AffineTransform_SSE(ImageRun, ImageRun_cut, ImageRun_cut_mask, ccROIpose, 1.0, 1.0, 1, 1, 1, 0);
	this->MatchImage = ImageRun_cut(this->TrainROI).clone();
	this->MatchImage_mask = ImageRun_cut_mask(this->TrainROI).clone();
	//【3】图像归一化
	if (NormalizeType==0) {
		//0:Identity
		this->MatchImageNormalized = this->MatchImage.clone();
	}
	else if (NormalizeType == 1) {
		//1:Histogram Equalization 
		cv::equalizeHist(this->MatchImage, this->MatchImageNormalized);
	}
	else if (NormalizeType == 2) {
		//2:Match Tails 
		std::vector<uchar> pixels;
		pixels.assign(this->MatchImage.begin<uchar>(), this->MatchImage.end<uchar>());
		std::sort(pixels.begin(), pixels.end());

		int total = pixels.size();
		uchar low = pixels[total * this->tailpercentlow_MatchTails / 100];
		uchar high = pixels[total * (100 - this->tailpercenthigh_MatchTails) / 100];

		this->MatchImageNormalized = this->MatchImage.clone();
		for (int y = 0; y < this->MatchImage.rows; ++y) {
			for (int x = 0; x < this->MatchImage.cols; ++x) {
				uchar val = this->MatchImage.at<uchar>(y, x);
				float norm_val = 255.0f * (val - low) / (float)(high - low + 1e-5);
				norm_val = std::min(std::max(norm_val, 0.0f), 255.0f);
				this->MatchImageNormalized.at<uchar>(y, x) = (uchar)(norm_val);
			}
		}
	}
	else if (NormalizeType == 3) {
		//3:Mean and Standard Deviation
		cv::Scalar mean_run, std_run;
		cv::meanStdDev(this->MatchImage, mean_run, std_run);
		//
		if (this->TrainedPatternImage.empty()) {
			this->MatchImageNormalized = this->MatchImage.clone();
		}
		else {
			cv::Scalar mean_ref, std_ref;
			cv::meanStdDev(this->TrainedPatternImage, mean_ref, std_ref);
			//
			this->MatchImageNormalized = this->MatchImage.clone();
			for (int y = 0; y < this->MatchImage.rows; ++y) {
				for (int x = 0; x < this->MatchImage.cols; ++x) {
					float val = this->MatchImage.at<uchar>(y, x);
					float val_norm = ((val - mean_run[0]) / (std_run[0] + 1e-6)) * std_ref[0] + mean_ref[0];
					val_norm = std::min(std::max(val_norm, 0.0f), 255.0f);
					this->MatchImageNormalized.at<uchar>(y, x) = (uchar)(val_norm);
				}
			}
		}
	}
	else if (NormalizeType == 4) {
		// Robust Line Fit (简化线性拟合替代)
		if (this->TrainedPatternImage.empty()) {
			this->MatchImageNormalized = this->MatchImage.clone();
		}
		else {
			cv::Scalar mean_run, std_run, mean_ref, std_ref;
			cv::meanStdDev(this->MatchImage, mean_run, std_run);
			cv::meanStdDev(this->TrainedPatternImage, mean_ref, std_ref);
			//
			double a = std_ref[0] / (std_run[0] + 1e-6);
			double b = mean_ref[0] - a * mean_run[0];
			//
			this->MatchImageNormalized = this->MatchImage.clone();
			for (int y = 0; y < this->MatchImage.rows; ++y) {
				for (int x = 0; x < this->MatchImage.cols; ++x) {
					float val = this->MatchImage.at<uchar>(y, x);
					float val_norm = a * val + b;
					val_norm = std::min(std::max(val_norm, 0.0f), 255.0f);
					this->MatchImageNormalized.at<uchar>(y, x) = (uchar)(val_norm);
				}
			}
		}
	}
	else if (NormalizeType == 5) {
		//5:Local Correction
		this->MatchImageNormalized = this->MatchImage.clone();
		//
		int half_w = this->kernalwidth_LocalCorrection / 2;
		int half_h = this->kernalheight_LocalCorrection / 2;
		//
		for (int y = 0; y < this->MatchImage.rows; ++y) {
			for (int x = 0; x < this->MatchImage.cols; ++x) {
				int x0 = std::max(0, x - half_w);
				int y0 = std::max(0, y - half_h);
				int x1 = std::min(this->MatchImage.cols, x + half_w + 1);
				int y1 = std::min(this->MatchImage.rows, y + half_h + 1);
				//
				cv::Rect roi(x0, y0, x1 - x0, y1 - y0);
				cv::Mat patch = this->MatchImage(roi);
				//
				cv::Scalar mean, stddev;
				cv::meanStdDev(patch, mean, stddev);
				//
				float val = this->MatchImage.at<uchar>(y, x);
				float val_norm = ((val - mean[0]) / (stddev[0] + 1e-6)) * 30 + 128;  // 映射到 [0,255]
				val_norm = std::min(std::max(val_norm, 0.0f), 255.0f);
				this->MatchImageNormalized.at<uchar>(y, x) = static_cast<uchar>(val_norm);
			}
		}
	}
	else if (NormalizeType == 6) {
		//6:Enhanced Local Correction
		this->MatchImageNormalized = this->MatchImage.clone();
		//
		int half_w = this->kernalwidth_LocalCorrection / 2;
		int half_h = this->kernalheight_LocalCorrection / 2;
		//
		for (int y = 0; y < this->MatchImage.rows; ++y) {
			for (int x = 0; x < this->MatchImage.cols; ++x) {
				int x0 = std::max(0, x - half_w);
				int y0 = std::max(0, y - half_h);
				int x1 = std::min(this->MatchImage.cols, x + half_w + 1);
				int y1 = std::min(this->MatchImage.rows, y + half_h + 1);
				//
				cv::Rect roi(x0, y0, x1 - x0, y1 - y0);
				cv::Mat patch = this->MatchImage(roi).clone();
				// 直方图裁剪（截断最低和最高 2% 灰度）
				patch = patch.reshape(1, patch.total());
				std::sort(patch.begin<uchar>(), patch.end<uchar>());
				int total = patch.total();
				uchar low_clip = patch.at<uchar>(total * 0.02);
				uchar high_clip = patch.at<uchar>(total * 0.98);
				//
				float val = this->MatchImage.at<uchar>(y, x);
				val = std::min(std::max(val, float(low_clip)), float(high_clip));
				// 再做标准化
				patch = patch.reshape(1, y1 - y0); // 恢复形状
				cv::Scalar mean, stddev;
				cv::meanStdDev(patch, mean, stddev);
				//
				float val_norm = ((val - mean[0]) / (stddev[0] + 1e-6)) * 30 + 128;
				val_norm = std::min(std::max(val_norm, 0.0f), 255.0f);
				this->MatchImageNormalized.at<uchar>(y, x) = static_cast<uchar>(val_norm);
			}
		}
		// 最后进行轻微平滑处理（使边界更自然）
		cv::GaussianBlur(this->MatchImageNormalized, this->MatchImageNormalized, cv::Size(3, 3), 0.8);
	}
	//【3】计算差异图像和阈值图像
	//计算原始差异图像(this->MatchImageNormalized和TrainedPatternImage作差)
	//比较原始差异图像与阈值图像，对于超过阈值图像中对应值的原始差异图像中的像素值进行保存，小于阈值图像中对应值的像素值置零,生成阈值差异图像
	if (this->IfCount_DifferenceImageAbsolute) {
		this->DifferenceImageAbsolute = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	if (this->IfCount_DifferenceImageRawAbsolute) {
		this->DifferenceImageRawAbsolute = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	if (this->IfCount_DifferenceImageBrighter) {
		this->DifferenceImageBrighter = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	if (this->IfCount_DifferenceImageRawBrighter) {
		this->DifferenceImageRawBrighter = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	if (this->IfCount_DifferenceImageDarker) {
		this->DifferenceImageDarker = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	if (this->IfCount_DifferenceImageRawDarker) {
		this->DifferenceImageRawDarker = cv::Mat::zeros(this->MatchImageNormalized.size(), this->MatchImageNormalized.type());
	}
	//
	for (int r = 0; r < this->MatchImageNormalized.rows; r++) {
		for (int c = 0; c < this->MatchImageNormalized.cols; c++) {
			int sub = this->MatchImageNormalized.at<uchar>(r, c) - this->TrainedPatternImage.at<uchar>(r, c);
			int thre = this->TrainedThresholdImage.at<uchar>(r, c);
			if (this->IfCount_DifferenceImageAbsolute || this->IfCount_DifferenceImageRawAbsolute) {
				this->DifferenceImageAbsolute.at<uchar>(r, c) = abs(sub);
				if (this->IfCount_DifferenceImageRawAbsolute) {
					if (abs(sub)> thre) {
						this->DifferenceImageRawAbsolute.at<uchar>(r, c) = abs(sub);
					}
				}
			}
			if (this->IfCount_DifferenceImageBrighter || this->IfCount_DifferenceImageRawBrighter) {
				if (sub > 0) {
					this->DifferenceImageBrighter.at<uchar>(r, c) = sub;
				}
				if (this->IfCount_DifferenceImageRawAbsolute) {
					if (abs(sub) > thre) {
						this->DifferenceImageRawBrighter.at<uchar>(r, c) = abs(sub);
					}
				}
			}
			if (this->IfCount_DifferenceImageDarker || this->IfCount_DifferenceImageRawDarker) {
				if (sub < 0) {
					this->DifferenceImageBrighter.at<uchar>(r, c) = -sub;
				}
				if (this->IfCount_DifferenceImageRawDarker) {
					if (abs(sub) > thre) {
						this->DifferenceImageRawDarker.at<uchar>(r, c) = abs(sub);
					}
				}
			}
		}
	}
	return true;
}





//Sobel相关
bool are_m128i_equal(__m128i a, __m128i b) {
	__m128i result = _mm_cmpeq_epi8(a, b);
	int mask = _mm_movemask_epi8(result);
	return mask == 0xFFFF;
}

bool  PatInspect::is_first_8bytes_all_ones_(__m128i value) {
	return are_m128i_equal(value, tocompare);
}

bool PatInspect::IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	unsigned char Table[65026];
	for (int Y = 0; Y < 65026; Y++) {
		Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	}

	//
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X;
		//[1]
		for (X = 0; X < Width; X += 8)
		{
			//[1]加载数据
			__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
			__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
			__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);

			__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
			__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);

			__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
			__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
			__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);

			//[2]
			__m128i GX16 = _mm_abs_epi16(_mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2)));
			__m128i GY16 = _mm_abs_epi16(_mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2)));

			////sum_sqrt
			__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
			__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
			__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL, GXYL))));
			__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH, GXYH))));
			_mm_storel_epi64((__m128i *)(LinePD + X), _mm_srli_epi16(_mm_packus_epi16(_mm_packus_epi32(ResultL, ResultH), Zero), 2));

			//sum_abs
			//__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
			//__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
			//__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL,GXYL))));
			//__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH,GXYH))));
			//_mm_storel_epi64((__m128i *)(LinePD + X), _mm_packus_epi16(_mm_add_epi16(GX16, GY16), Zero));

		}
		//处理剩余
		for (; X < Width; X++) {
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
		}
	}
	std::free(RowCopy);
	return true;
}

bool PatInspect::IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Mask, unsigned char *Dest, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;
	////////////【1】
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;
	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;
	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);
	std::memcpy(First, Second, (Width + 2));                                               //    第一行和第二行一样
	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);
	int BlockSize = 16, Block = Width / BlockSize;
	////////////【2】
	//处理Mask
	unsigned char *RowCopyMask = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopyMask == NULL) {
		std::free(RowCopy);
		return false;
	}
	unsigned char *FirstMask = RowCopyMask;
	unsigned char *SecondMask = RowCopyMask + (Width + 2);
	unsigned char *ThirdMask = RowCopyMask + (Width + 2) * 2;
	memcpy(SecondMask, Mask, 1);
	memcpy(SecondMask + 1, Mask, Width);													//	拷贝数据到中间位置
	memcpy(SecondMask + (Width + 1), Mask + (Width - 1), 1);
	memcpy(FirstMask, SecondMask, (Width + 2));
	memcpy(ThirdMask, Mask + Stride, 1);													//	拷贝第二行数据
	memcpy(ThirdMask + 1, Mask + Stride, Width);
	memcpy(ThirdMask + (Width + 1), Mask + Stride + (Width - 1), 1);
	//
	__m128i zero128 = _mm_setzero_si128();
	//
	unsigned char Table[65026];
	for (int Y = 0; Y < 65026; Y++) {
		Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	}

	//
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		//
		unsigned char *MaskPS = Mask + Y * Stride;
		//
		if (Y != 0){
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
			unsigned char *TempMask = FirstMask; FirstMask = SecondMask; SecondMask = ThirdMask; ThirdMask = TempMask;

		}
		if (Y == Height - 1){
			std::memcpy(Third, Second, (Width + 2));
			std::memcpy(ThirdMask, SecondMask, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
			//
			memcpy(ThirdMask, Mask + (Y + 1) * Stride, 1);
			memcpy(ThirdMask + 1, Mask + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(ThirdMask + (Width + 1), Mask + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X;
		//[1]
		for (X = 0; X < Width; X += 8){
			//
			__m128i FirstP0Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X));
			__m128i FirstP1Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X + 1));
			__m128i FirstP2Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X + 2));
			__m128i SecondP0Mask = _mm_loadl_epi64((__m128i *)(SecondMask + X));
			__m128i SecondP2Mask = _mm_loadl_epi64((__m128i *)(SecondMask + X + 2));
			__m128i ThirdP0Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X));
			__m128i ThirdP1Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X + 1));
			__m128i ThirdP2Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X + 2));
			__m128i SurroundingMaskFlag = _mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(FirstP0Mask, FirstP1Mask)
				, FirstP2Mask), SecondP0Mask), SecondP2Mask), ThirdP0Mask), ThirdP1Mask), ThirdP2Mask);
			//
			//如果全是0直接全部赋0
			if (is_first_8bytes_all_ones_(SurroundingMaskFlag) == false) {
				_mm_storel_epi64((__m128i *)(LinePD + X), zero128);
				continue;
			}
			else {
				//[1]加载数据
				__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
				__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
				__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);

				__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
				__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);

				__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
				__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
				__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);

				//[2]
				__m128i GX16 = _mm_abs_epi16(_mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2)));
				__m128i GY16 = _mm_abs_epi16(_mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2)));

				////sum_sqrt
				__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
				__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
				__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL, GXYL))));
				__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH, GXYH))));
				_mm_storel_epi64((__m128i *)(LinePD + X), _mm_srli_epi16(_mm_packus_epi16(_mm_packus_epi32(ResultL, ResultH), Zero), 2));
			}
		}
		//处理剩余
		for (; X < Width; X++) {
			if (FirstMask[X] == 0 ||
				FirstMask[X + 1] == 0 ||
				FirstMask[X + 2] == 0 ||
				SecondMask[X] == 0 ||
				SecondMask[X + 2] == 0 ||
				ThirdMask[X] == 0 ||
				ThirdMask[X + 1] == 0 ||
				ThirdMask[X + 2] == 0) {
				//
				LinePD[X] = 0;
				continue;
			}
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
		}
	}
	std::free(RowCopy);
	return true;
}





//affinetransform相关
void PatInspect::MapPoint__(float x, float y, float& newx, float& newy, double TranslationX, double TranslationY, double Rotation) {
	double sinRotation = sin(Rotation);
	double cosRotation = cos(Rotation);
	//
	newx = x * cosRotation - y * sinRotation + TranslationX;
	newy = x * sinRotation + y * cosRotation + TranslationY;
}


__m128 PatInspect::abs_m128(__m128 x) {
	__m128 signBitsMask = _mm_set1_ps(-0.0f);

	// 将输入寄存器的每个元素的符号位取反，并与原始寄存器进行按位与操作
	x = _mm_andnot_ps(signBitsMask, x);

	return x;
}


vector<cv::Point2f>  PatInspect::ComputeVertices(const ccInsAffinedRect& rect)
{

	const float Centerx = rect.CenterX;
	const float Centery = rect.CenterY;
	const float HalfLengthx = rect.SideXLength / 2;
	const float HalfLengthy = rect.SideYLength / 2;
	const float theta = rect.Rotation;
	const float skew = rect.Skew;
	//
	float sinskew = sin(rect.Skew);
	float cosskew = cos(rect.Skew);
	// 
	vector<cv::Point2f> pointsorin(4);
	pointsorin[0] = { -(HalfLengthx + HalfLengthy * sinskew), HalfLengthy * cosskew };
	pointsorin[1] = { -(HalfLengthx - HalfLengthy * sinskew), -HalfLengthy * cosskew };
	pointsorin[2] = { HalfLengthx + HalfLengthy * sinskew , -HalfLengthy * cosskew };
	pointsorin[3] = { HalfLengthx - HalfLengthy * sinskew , HalfLengthy * cosskew };
	//
	vector<cv::Point2f> points(4);
	MapPoint__(pointsorin[0].x, pointsorin[0].y, points[0].x, points[0].y, Centerx, Centery, theta);
	MapPoint__(pointsorin[1].x, pointsorin[1].y, points[1].x, points[1].y, Centerx, Centery, theta);
	MapPoint__(pointsorin[2].x, pointsorin[2].y, points[2].x, points[2].y, Centerx, Centery, theta);
	MapPoint__(pointsorin[3].x, pointsorin[3].y, points[3].x, points[3].y, Centerx, Centery, theta);

	return points;
}

void PatInspect::MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy,
	double matrixtransform00, double matrixtransform01, double matrixtransform10, double matrixtransform11,
	double translationX, double translationY) {
	outputPointx = matrixtransform00 * inputPointx + matrixtransform01 * inputPointy + translationX;
	outputPointy = matrixtransform10 * inputPointx + matrixtransform11 * inputPointy + translationY;
}


bool PatInspect::AffineTransform_SSE(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, float ScalingX, float ScalingY,
	int IfROI,int IfCreateOutputMask,int ClipMode,int ClipFillValue) {

	int height = imageInput.rows;
	int width = imageInput.cols;
	if (width == 0 || height == 0) {
		return false;
	}

	//[0]如果用户是想用当前的工具实现resize的功能
	if (IfROI == 0) {
		//
		int resultheight = (int)round(ROI.SideYLength)* ScalingY;
		int resultwidth = (int)round(ROI.SideXLength)* ScalingX;
		//
		cv::resize(imageInput, imageResult, cv::Size(resultwidth, resultheight), 0, 0, cv::INTER_CUBIC);
		//
		if (IfCreateOutputMask != 0) {
			imageResultMask = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(1));
		}
		else {
			imageResultMask = cv::Mat(0, 0, CV_8UC1);
		}
	}



	//[1]计算ROI的四个顶点
	vector<cv::Point2f> pointsROI = ComputeVertices(ROI);




	//[2]判断ROI是否存在越界,当error模式下越界直接返回
	if (ClipMode == 2) {
		float Minx, Miny, Maxx, Maxy;
		Minx = CountMin({ pointsROI[0].x,pointsROI[1].x, pointsROI[2].x, pointsROI[3].x });
		Miny = CountMin({ pointsROI[0].y,pointsROI[1].y, pointsROI[2].y, pointsROI[3].y });
		Maxx = CountMax({ pointsROI[0].x,pointsROI[1].x, pointsROI[2].x, pointsROI[3].x });
		Maxy = CountMax({ pointsROI[0].y,pointsROI[1].y, pointsROI[2].y, pointsROI[3].y });
		//
		if (Minx<0 || Miny<0 || Maxx>width || Maxy>height) {
			//直接报错
			if (imageInput.channels() == 1) {
				if (imageInput.type() == CV_8UC1) {
					imageResult = cv::Mat(0, 0, CV_8UC1);
					imageResultMask = cv::Mat(0, 0, CV_8UC1);
				}
				else {
					imageResult = cv::Mat(0, 0, CV_16UC1);
					imageResultMask = cv::Mat(0, 0, CV_8UC1);
				}
			}
			else {
				imageResult = cv::Mat(0, 0, CV_8UC3);
				imageResultMask = cv::Mat(0, 0, CV_8UC1);
			}
			return false;
		}
	}


	//[3]
	//[3-1]
	int resultheight = (int)round(ROI.SideYLength)* ScalingY;
	int resultwidth = (int)round(ROI.SideXLength)* ScalingX;
	//
	if (imageInput.channels() == 1) {
		if (imageInput.type() == CV_8UC1) {
			imageResult = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(ClipFillValue));
		}
	}
	//[3-2]
	if (IfCreateOutputMask != 0) {
		imageResultMask = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(255));
	}
	else {
		imageResultMask = cv::Mat(0, 0, CV_8UC1);
	}


	//[4]
	vector<cv::Point2f> src{ pointsROI[0] ,pointsROI[1] ,pointsROI[2] };
	vector<cv::Point2f> dst = { cv::Point2f(0, resultheight), cv::Point2f(0, 0), cv::Point2d(resultwidth, 0) };
	//
	//cv::Mat M = cv::getAffineTransform(src, dst);
	cv::Mat MInvert = cv::getAffineTransform(dst, src);
	Eigen::Matrix<double, 2, 2> matrixtransform;
	matrixtransform(0, 0) = MInvert.at<double>(0, 0);
	matrixtransform(0, 1) = MInvert.at<double>(0, 1);
	matrixtransform(1, 0) = MInvert.at<double>(1, 0);
	matrixtransform(1, 1) = MInvert.at<double>(1, 1);
	double translationX = MInvert.at<double>(0, 2);
	double translationY = MInvert.at<double>(1, 2);
	//
	int flagcount = 0;
	//
	//[5]加速准备
	double m00 = MInvert.at<double>(0, 0);
	double m01 = MInvert.at<double>(0, 1);
	double m10 = MInvert.at<double>(1, 0);
	double m11 = MInvert.at<double>(1, 1);
	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
	double m02_ori = MInvert.at<double>(0, 2);
	double m12_ori = MInvert.at<double>(1, 2);
	//
	float p1s[8];
	float p2s[8];
	float p3s[8];
	float p4s[8];
	alignas(32) float floatValues[8];
	float x_lows_[8], y_lows_[8];
	__m128 m00s = _mm_set1_ps(m00);
	__m128 m10s = _mm_set1_ps(m10);
	__m128 m01s = _mm_set1_ps(m01);
	__m128 m11s = _mm_set1_ps(m11);
	__m128 m02s = _mm_set1_ps(m02_ori);
	__m128 m12s = _mm_set1_ps(m12_ori);
	//
	int temp, tempa, tempb;




	//
	if (imageInput.channels() == 1) {
		if (imageInput.type() == CV_8UC1) {
			//
			uchar* ImageInputdata = imageInput.data;
			int ImageInputstep = imageInput.step;
			//
			float m01r = m02 - m01;
			float m11r = m12 - m11;
			//8位灰度图像
			for (int r = 0; r < resultheight; r++) {
				//
				m01r += m01;
				m11r += m11;
				//
				float x_ori = m01r - m00;
				float y_ori = m11r - m10;
				//
				__m128 x_oris_r = _mm_add_ps(_mm_mul_ps(m01s, _mm_set1_ps(r + 0.5)), m02s);
				__m128 y_oris_r = _mm_add_ps(_mm_mul_ps(m11s, _mm_set1_ps(r + 0.5)), m12s);
				//
				double x_ori_r = m01 * (r + 0.5) + m02_ori;
				double y_ori_r = m11 * (r + 0.5) + m12_ori;
				//
				uchar* ImageResultdata = imageResult.ptr<uchar>(r);
				//
				int c = 0;
				for (; c < resultwidth - 3; c += 4) {
					__m128 inputxs = _mm_set_ps(c + 3.5, c + 2.5, c + 1.5, c + 0.5);
					//将目标点map回原图
					__m128 x_oris = _mm_add_ps(_mm_mul_ps(inputxs, m00s), x_oris_r);
					__m128 y_oris = _mm_add_ps(_mm_mul_ps(inputxs, m10s), y_oris_r);
					//双线性插值
					__m128 x_ori_floors = _mm_floor_ps(x_oris);
					__m128 y_ori_floors = _mm_floor_ps(y_oris);
					__m128 xtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(x_oris, x_ori_floors), halfones), highBitsMask), fuones);
					__m128 x_lows = _mm_add_ps(x_ori_floors, xtemp);
					__m128 ytemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(y_oris, y_ori_floors), halfones), highBitsMask), fuones);
					__m128 y_lows = _mm_add_ps(y_ori_floors, ytemp);

					__m128 as_temp = _mm_sub_ps(_mm_sub_ps(y_oris, y_lows), halfones);
					__m128 a = abs_m128(as_temp);
					__m128 bs_temp = _mm_add_ps(_mm_sub_ps(x_lows, x_oris), onehalfones);
					__m128 b = abs_m128(bs_temp);
					//
					//如果越界，设为0
					_mm_storeu_ps(x_lows_, x_lows);
					_mm_storeu_ps(y_lows_, y_lows);
					//
					for (int i = 0; i < 4; i++) {
						int x_low = x_lows_[i];
						int y_low = y_lows_[i];
						//
						if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
							//存在出界
							if (IfCreateOutputMask != 0) {
								imageResultMask.at<uchar>(r, c + i) = 0;
							}
							//
							p1s[i] = ClipFillValue;
							p2s[i] = ClipFillValue;
							p3s[i] = ClipFillValue;
							p4s[i] = ClipFillValue;
							continue;
						}
						else {
							//
							p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
							p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
							p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
							p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
						}
					}
					//
					__m128 p1 = _mm_load_ps(p1s);
					__m128 p2 = _mm_load_ps(p2s);
					__m128 p3 = _mm_load_ps(p3s);
					__m128 p4 = _mm_load_ps(p4s);
					//
					__m128 a_1 = _mm_sub_ps(all1, a);
					__m128 b_1 = _mm_sub_ps(all1, b);
					//
					__m128 temp1 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p1, b), _mm_mul_ps(p2, b_1)), a_1);
					__m128 temp2 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p4, b), _mm_mul_ps(p3, b_1)), a);					//
					_mm_storeu_ps(floatValues, temp2);
					for (int i = 0; i < 4; ++i) {
						// 确保值在 0-255 范围内，并强制转换为 uchar
						ImageResultdata[c + i] = static_cast<unsigned char>(std::min(std::max(floatValues[i], 0.0f), 255.0f));
					}
				}
				//
				for (; c < resultwidth; c++) {
					//
					double x_ori, y_ori;
					MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, m00, m01, m10, m11, translationX, translationY);
					//
					int x_low, y_low, x_up, y_up;
					if (x_ori - floor(x_ori) > 0.5) {
						x_low = floor(x_ori);
						x_up = floor(x_ori) + 1;
					}
					else {
						x_low = floor(x_ori) - 1;
						x_up = floor(x_ori);
					}
					if (y_ori - floor(y_ori) > 0.5) {
						y_low = floor(y_ori);
						y_up = floor(y_ori) + 1;
					}
					else {
						y_low = floor(y_ori) - 1;
						y_up = floor(y_ori);
					}
					//
					flagcount = 0;
					if (x_low < 0 || x_low >= width) {
						flagcount++;
					}
					if (y_low < 0 || y_low >= height) {
						flagcount++;
					}
					if (x_up < 0 || x_up >= width) {
						flagcount++;
					}
					if (y_up < 0 || y_up >= height) {
						flagcount++;
					}
					//
					if (flagcount > 0) {
						//存在出界
						if ( IfCreateOutputMask != 0) {
							imageResultMask.at<uchar>(r, c) = 0;
						}
						continue;
					}
					else {
						float p1 = 0, p2 = 0, p3 = 0, p4 = 0;
						p1 = imageInput.at<uchar>(y_low, x_low);
						p2 = imageInput.at<uchar>(y_low, x_up);
						p3 = imageInput.at<uchar>(y_up, x_up);
						p4 = imageInput.at<uchar>(y_up, x_low);
						//
						float a = abs(y_ori - (y_low + 0.5));
						float b = abs(x_up + 0.5 - x_ori);
						//
						int grayvalReal = floor(((1 - a)*(p2*(1 - b) + p1 * b) + a * (p3*(1 - b) + p4 * b)));
						ImageResultdata[c] = grayvalReal;
					}
				}
			}
		}
	}

	

	return true;

}





ccInsAffinedRect PatInspect::ComputeAffinedRectFromQuad(const cv::Point2d& p0,const cv::Point2d& p1,const cv::Point2d& p2,const cv::Point2d& p3)
{
	ccInsAffinedRect rect;

	// 向量定义
	cv::Point2d vecX = p1 - p0;
	cv::Point2d vecY = p3 - p0;

	// 中心
	cv::Point2d center = (p0 + p2) * 0.5;
	rect.CenterX = center.x;
	rect.CenterY = center.y;

	// 主方向长度
	double lenX = std::sqrt(vecX.x * vecX.x + vecX.y * vecX.y);
	rect.SideXLength = lenX;

	// 主方向单位向量
	cv::Point2d dirX = vecX * (1.0 / lenX);

	// 垂直方向投影长度作为 SideYLength
	double projY = vecY.x * dirX.y - vecY.y * dirX.x; // 垂直方向分量
	rect.SideYLength = std::abs(projY);

	// 主方向角度
	rect.Rotation = std::atan2(vecX.y, vecX.x); // 弧度

	// 剪切角：vecY 在 dirX 上的投影（夹角）
	double dot = vecY.x * dirX.x + vecY.y * dirX.y;
	double skewAngle = std::atan2(dot, projY); // 投影方向与垂直方向形成的角度
	rect.Skew = skewAngle;

	return rect;
}