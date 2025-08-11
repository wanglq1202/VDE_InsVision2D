#include"pch.h"
#include"InsBlobConnection.h"







//【分割1】固定阈值分割出二值图像
bool InsBlobConnection::ThresholdHardAbs_Double(cv::Mat& ImageInput) {
	bool flag;
	flag = thresholdhardabs(ImageInput, this->ThreshLow, this->ThreshHigh, 255, 0);
	if (flag == 0) {
		return false;
	}
	return true;
}


//【分割1】固定阈值分割出二值图像（Polarity:1,提亮区，0，提暗区）
bool InsBlobConnection::ThresholdHardAbs_Single(cv::Mat& ImageInput) {
	bool flag;
	if (this->Polarity == 1) {   //Polarity == 1
		if (this->InputDepth==0 && this->Thresh + 1 <= 255) {
			flag = thresholdhardabs(ImageInput, this->Thresh + 1, 255, 255, 0);
		}
		else if (this->InputDepth == 1 && this->Thresh + 1 <= 65535) {
			flag = thresholdhardabs(ImageInput, this->Thresh + 1, 65535, 255, 0);
		}
		else {
			ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(0));
		}
	}
	else {
		if (this->Thresh - 1 >= 0) {
			flag = thresholdhardabs(ImageInput, 0, this->Thresh - 1, 255, 0);
		}
		else {
			ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(0));
		}
	}
	//
	if (flag == 0) {
		return false;
	}
	//
	return true;
}



//【分割2】局部阈值分割分割出二值图像（flag:1,提高灰度，0，提低灰度）
bool InsBlobConnection::DynThreshold(cv::Mat& ImageInput) {
	bool Flag;
	Flag = dynthreshold(ImageInput, this->ksizeDyn, this->ThreDyn, this->Polarity, 255, 0);
	if (Flag == 0) {
		return false;
	}
	return true;
}




//【分割3】相对阈值分割（这个实现的有问题还需要再研究一下visionpro的取值）
bool InsBlobConnection::ThresholdHardRela(cv::Mat& ImageInput) {
	bool flag;
	//
	flag = thresholdhardrela(ImageInput, this->TailPercentLeft, this->TailPercentRight, this->ThrePersent, this->Polarity, 255, 0);
	if (flag == 0) {
		return false;
	}
	//
	return true;
}




//【分割4】动态阈值分割(OTSU)
bool InsBlobConnection::ThresholdHardAuto(cv::Mat& ImageInput) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	bool flag;
	flag = thresholdhardauto(ImageInput, this->TailPercentLeft, this->TailPercentRight, this->Polarity, 255, 0);
	//
	if (flag == 0) {
		return false;
	}
	return true;
}





//【private1】固定硬阈值分割
bool InsBlobConnection::thresholdhardabs(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	if (ImageThresh.size() != this->ImageMaskCut.size() || ImageThresh.type() != this->ImageMaskCut.type()) {
		ImageThresh = cv::Mat::zeros(this->ImageMaskCut.size(), CV_8UC1);
	}
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//
	if (this->InputDepth==0) {
		ThresholdTraverve_128_8grey(ImageInput, this->ImageMaskCut, ThreshLow, ThreshHigh, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);
	}
	else {
		ThresholdTraverve_128_16grey(ImageInput, this->ImageMaskCut, ThreshLow, ThreshHigh, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);
	}
	return true;
}




//【private2】固定局部阈值分割
//flag:1:高阈值  0：低阈值
bool InsBlobConnection::dynthreshold(const cv::Mat& ImageInput, int ksize, int Thresh, int flag, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1 || ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//ksize防呆
	if (ksize <= 0) {
		ksize = 1;
	}
	if (ksize > min(ImageInput.cols, ImageInput.rows)) {
		ksize = min(ImageInput.cols, ImageInput.rows);
	}
	if (ksize % 2 == 0) {
		ksize -= 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//均值滤波
	if (ksize < 0) {
		ksize = 4;
	}
	else if (ksize % 2 == 1) {
		ksize += 1;
	}
	cv::Mat ImageblurCut;
	cv::Mat temp = ImageInput(this->maskrect.Trans()).clone();
	//
	if (this->InputDepth == 0) {
		this->IM_BoxBlur_8grey(temp, ImageblurCut, ksize);
		//
		cv::Mat Imageblur = cv::Mat(ImageInput.size(), ImageInput.type());
		ImageblurCut.copyTo(Imageblur(this->maskrect.Trans()));
		//
		//动态阈值
		if (flag == 1) {
			cv::Mat ImageSub = ImageInput - Imageblur;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 255;
			ThresholdTraverve_128_8grey(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);
			//
			return true;
		}
		else {
			cv::Mat ImageSub = Imageblur - ImageInput;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 255;
			ThresholdTraverve_128_8grey(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);
			//
			return true;
		}
	}
	else {
		//this->IM_BoxBlur_16grey(temp, ImageblurCut, ksize);
		cv::boxFilter(temp, ImageblurCut, CV_16UC1, cv::Size(ksize, ksize));


		//
		cv::Mat Imageblur = cv::Mat(ImageInput.size(), ImageInput.type());
		ImageblurCut.copyTo(Imageblur(this->maskrect.Trans()));
		//
		//动态阈值
		if (flag == 1) {
			cv::Mat ImageSub = ImageInput - Imageblur;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 65535;
			ThresholdTraverve_128_16grey(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);

			return true;
		}
		else {
			cv::Mat ImageSub = Imageblur - ImageInput;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 65535;
			ThresholdTraverve_128_16grey(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);
			//
			return true;
		}
	}
	//
	return true;
}




//【private3】固定相对阈值分割
bool InsBlobConnection::thresholdhardrela(const cv::Mat& ImageInput, double TailPercentLeft, double TailPercentRight,
	double ThrePersent, int Polarity, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//相对阈值防呆
	if (ThrePersent < 0) {
		ThrePersent = 0;
	}
	else if (ThrePersent > 1) {
		ThrePersent = 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//
	if (this->InputDepth==0) {
		//计算高低尾阈值
		int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
		vector<int> hist(256, 0);
		int nums = 0;
		//
		int rowstart = max(0, this->offsetMaskCut_y);
		int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
		int colstart = max(0, this->offsetMaskCut_x);
		int colend = min(ImageInput.cols, int(this->maskrect.x + this->maskrect.width));
		//
		for (int r = rowstart; r < rowend; r++) {
			const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
			const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
			for (int c = colstart; c < colend; c++) {
				if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
					hist[ptr_ImageInput[c]] += 1;
					nums += 1;
				}
			}
		}
		//
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < hist.size(); i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
				break;
			}
		}
		ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
		int ThreshLowhardrela = 0, ThreshHighhardrela = 255;
		if (Polarity == 1) {
			//提白块
			ThreshLowhardrela = ThreshTail;
			ThreshHighhardrela = 255;
		}
		else {
			//提黑块
			ThreshLowhardrela = 0;
			ThreshHighhardrela = ThreshTail;
		}
		//
		ThresholdTraverve_Tail_128_8grey(ImageInput, this->ImageMaskCut, ThreshLowhardrela, ThreshHighhardrela, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	else {
		//计算高低尾阈值
		int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
		vector<int> hist(65536, 0);
		int nums = 0;
		//
		int rowstart = max(0, this->offsetMaskCut_y);
		int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
		int colstart = max(0, this->offsetMaskCut_x);
		int colend = min(ImageInput.cols, int(this->maskrect.x + this->maskrect.width));
		//
		for (int r = rowstart; r < rowend; r++) {
			const ushort* ptr_ImageInput = ImageInput.ptr<ushort>(r);
			const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
			for (int c = colstart; c < colend; c++) {
				if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
					hist[ptr_ImageInput[c]] += 1;
					nums += 1;
				}
			}
		}
		//
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < hist.size(); i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
				break;
			}
		}
		ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
		int ThreshLowhardrela = 0, ThreshHighhardrela = 65535;
		if (Polarity == 1) {
			//提白块
			ThreshLowhardrela = ThreshTail;
			ThreshHighhardrela = 65535;
		}
		else {
			//提黑块
			ThreshLowhardrela = 0;
			ThreshHighhardrela = ThreshTail;
		}
		//
		ThresholdTraverve_Tail_128_16grey(ImageInput, this->ImageMaskCut, ThreshLowhardrela, ThreshHighhardrela, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	//
	return true;
}



//【private4】固定自动阈值分割
bool InsBlobConnection::thresholdhardauto(const cv::Mat& ImageInput,
	double TailPercentLeft, double TailPercentRight, int Polarity,
	int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//
	if (this->InputDepth == 0) {
		//计算高低阈值
		int ThreshLowTail = -1, ThreshHighTail = -1;
		//vector<int> hist(256, 0);
		float hist[256] = { 0 };
		int nums = 0;
		//
		int rowstart = max(0, this->offsetMaskCut_y);
		int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
		int colstart = max(0, this->offsetMaskCut_x);
		int colend = min(ImageInput.cols, int(this->maskrect.x + this->maskrect.width));
		//
		for (int r = rowstart; r < rowend; r++) {
			const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
			const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
			for (int c = colstart; c < colend; c++) {
				if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
					hist[ptr_ImageInput[c]] += 1;
					nums += 1;
				}

			}
		}
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < 256; i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1) {
				break;
			}
		}
		//计算otsu阈值
		//CountIterationThresh/CountOstuThresh
		cv::Mat imageinput = ImageInput(this->maskrect.Trans()).clone();
		uchar ThreshAuto = CountOstuThresh_8grey(imageinput, hist);

		int ThreshLowauto = 0, ThreshHighauto = 255;
		if (Polarity == 1) {
			//提白块
			ThreshLowauto = ThreshAuto;
			ThreshHighauto = 255;
		}
		else {
			//提黑块
			ThreshLowauto = 0;
			ThreshHighauto = ThreshAuto;
		}
		//开始执行固定阈值分割
		ThresholdTraverve_Tail_128_8grey(ImageInput, this->ImageMaskCut, ThreshLowauto, ThreshHighauto, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	else {
		//计算高低阈值
		int ThreshLowTail = -1, ThreshHighTail = -1;
		float hist[65536] = { 0 };
		int nums = 0;
		//
		int rowstart = max(0, this->offsetMaskCut_y);
		int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
		int colstart = max(0, this->offsetMaskCut_x);
		int colend = min(ImageInput.cols, int(this->maskrect.x + this->maskrect.width));
		//
		for (int r = rowstart; r < rowend; r++) {
			const ushort* ptr_ImageInput = ImageInput.ptr<ushort>(r);
			const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
			for (int c = colstart; c < colend; c++) {
				if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
					hist[ptr_ImageInput[c]] += 1;
					nums += 1;
				}

			}
		}
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < 65536; i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1) {
				break;
			}
		}
		//计算otsu阈值
		//CountIterationThresh/CountOstuThresh
		cv::Mat imageinput = ImageInput(this->maskrect.Trans()).clone();
		uchar ThreshAuto = CountOstuThresh_16grey(imageinput, hist);

		int ThreshLowauto = 0, ThreshHighauto = 65535;
		if (Polarity == 1) {
			//提白块
			ThreshLowauto = ThreshAuto;
			ThreshHighauto = 65535;
		}
		else {
			//提黑块
			ThreshLowauto = 0;
			ThreshHighauto = ThreshAuto;
		}
		//开始执行固定阈值分割
		ThresholdTraverve_Tail_128_16grey(ImageInput, this->ImageMaskCut, ThreshLowauto, ThreshHighauto, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);

	}
	//
	return true;
}




////////////////////////////////////////////////////////////////////////////////nomask


//【分割1】固定阈值分割出二值图像
bool InsBlobConnection::ThresholdHardAbs_Double_nomask(cv::Mat& ImageInput) {
	bool flag = thresholdhardabs_nomask(ImageInput,
		this->ThreshLow, this->ThreshHigh, 255, 0);
	if (flag == 0) {
		return false;
	}
	//
	return true;
}


//【分割1】固定阈值分割出二值图像（Polarity:1,提亮区，0，提暗区）
bool InsBlobConnection::ThresholdHardAbs_Single_nomask(cv::Mat& ImageInput) {
	bool flag;
	if (this->Polarity == 1) {   //Polarity == 1
		if (this->InputDepth == 0 && this->Thresh + 1 <= 255) {
			flag = thresholdhardabs_nomask(ImageInput, this->Thresh + 1, 255, 255, 0);
		}
		else if (this->InputDepth == 1 && this->Thresh + 1 <= 65535) {
			flag = thresholdhardabs_nomask(ImageInput, this->Thresh + 1, 65535, 255, 0);
		}
		else {
			ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(0));
		}
	}
	else {
		if (this->Thresh - 1 >= 0) {
			flag = thresholdhardabs_nomask(ImageInput, 0, this->Thresh - 1, 255, 0);
		}
		else {
			ImageThresh = cv::Mat(ImageInput.size(), CV_8UC1, cv::Scalar(0));
		}
	}
	if (flag == 0) {
		return false;
	}
	//
	return true;
}



//【分割2】局部阈值分割分割出二值图像（flag:1,提高灰度，0，提低灰度）
bool InsBlobConnection::DynThreshold_nomask(cv::Mat& ImageInput) {
	bool Flag = dynthreshold_nomask(ImageInput, this->ksizeDyn, this->ThreDyn, this->Polarity, 255, 0);
	if (Flag == 0) {
		return false;
	}
	return true;
}




//【分割3】相对阈值分割（这个实现的有问题还需要再研究一下visionpro的取值）
bool InsBlobConnection::ThresholdHardRela_nomask(cv::Mat& ImageInput) {
	bool flag;
	flag = thresholdhardrela_nomask(ImageInput,
		this->TailPercentLeft, this->TailPercentRight, this->ThrePersent, this->Polarity, 255, 0);
	if (flag == 0) {
		return false;
	}
	return true;
}




//【分割4】动态阈值分割(OTSU)
bool InsBlobConnection::ThresholdHardAuto_nomask(cv::Mat& ImageInput) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	bool flag;
	flag = thresholdhardauto_nomask(ImageInput, this->TailPercentLeft,
		this->TailPercentRight, this->Polarity, 255, 0);
	//
	if (flag == 0) {
		return false;
	}
	return true;
}










//【private1】固定硬阈值分割
bool InsBlobConnection::thresholdhardabs_nomask(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//
	if (this->InputDepth==0) {
		ThresholdTraverve_128_nomask_8grey(ImageInput, ThreshLow, ThreshHigh, GrayFg, GrayBg);
	}
	else {
		ThresholdTraverve_128_nomask_16grey(ImageInput, ThreshLow, ThreshHigh, GrayFg, GrayBg);
	}
	//
	return true;
}




//【private2】固定局部阈值分割
//flag:1:高阈值  0：低阈值
bool InsBlobConnection::dynthreshold_nomask(const cv::Mat& ImageInput, int ksize, int Thresh, int flag, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1 || ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//ksize防呆
	if (ksize <= 0) {
		ksize = 1;
	}
	if (ksize > min(ImageInput.cols, ImageInput.rows)) {
		ksize = min(ImageInput.cols, ImageInput.rows);
	}
	if (ksize % 2 == 0) {
		ksize -= 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//均值滤波
	if (ksize < 0) {
		ksize = 4;
	}
	else if (ksize % 2 == 1) {
		ksize += 1;
	}
	//
	if (this->InputDepth==0) {
		cv::Mat ImageblurCut;
		this->IM_BoxBlur_8grey(ImageInput, ImageblurCut, ksize);
		//
		cv::Mat Imageblur = ImageblurCut;
		//
		//动态阈值
		if (flag == 1) {
			cv::Mat ImageSub = ImageInput - Imageblur;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 255;
			ThresholdTraverve_128_nomask_8grey(ImageSub, ThreshLowDyn, ThreshHighDyn, GrayFg, GrayBg);

			return true;
		}
		else {
			cv::Mat ImageSub = Imageblur - ImageInput;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 255;
			ThresholdTraverve_128_nomask_8grey(ImageSub, ThreshLowDyn, ThreshHighDyn, GrayFg, GrayBg);
			return true;
		}
	}
	else {
		cv::Mat ImageblurCut;
		this->IM_BoxBlur_16grey(ImageInput, ImageblurCut, ksize);
		//
		cv::Mat Imageblur = ImageblurCut;
		//
		//动态阈值
		if (flag == 1) {
			cv::Mat ImageSub = ImageInput - Imageblur;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 65535;
			ThresholdTraverve_128_nomask_16grey(ImageSub, ThreshLowDyn, ThreshHighDyn, GrayFg, GrayBg);

			return true;
		}
		else {
			cv::Mat ImageSub = Imageblur - ImageInput;
			//
			int ThreshLowDyn = Thresh;
			int ThreshHighDyn = 65535;
			ThresholdTraverve_128_nomask_16grey(ImageSub, ThreshLowDyn, ThreshHighDyn, GrayFg, GrayBg);
			return true;
		}
	}






	return true;
}




//【private3】固定相对阈值分割
bool InsBlobConnection::thresholdhardrela_nomask(const cv::Mat& ImageInput, double TailPercentLeft, double TailPercentRight,
	double ThrePersent, int Polarity, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//相对阈值防呆
	if (ThrePersent < 0) {
		ThrePersent = 0;
	}
	else if (ThrePersent > 1) {
		ThrePersent = 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//
	if (ImageThresh.size() != ImageInput.size() || ImageThresh.type() != ImageInput.type()) {
		ImageThresh = cv::Mat::zeros(ImageInput.size(), CV_8UC1);
	}
	//
	if (this->InputDepth==0) {
		//计算高低尾阈值
		int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
		vector<int> hist(256, 0);
		int nums = 0;
		//
		int rowstart = 0;
		int rowend = ImageInput.rows;
		int colstart = 0;
		int colend = ImageInput.cols;
		//
		for (int r = rowstart; r < rowend; r++) {
			const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
			for (int c = colstart; c < colend; c++) {
				hist[ptr_ImageInput[c]] += 1;
				nums += 1;
			}
		}
		//
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < hist.size(); i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
				break;
			}
		}
		ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
		int ThreshLowhardrela = 0, ThreshHighhardrela = 255;
		if (Polarity == 1) {
			//提白块
			ThreshLowhardrela = ThreshTail;
			ThreshHighhardrela = 255;
		}
		else {
			//提黑块
			ThreshLowhardrela = 0;
			ThreshHighhardrela = ThreshTail;
		}
		//
		ThresholdTraverve_Tail_128_nomask_8grey(ImageInput, ThreshLowhardrela, ThreshHighhardrela, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	else {
		//计算高低尾阈值
		int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
		vector<int> hist(65536, 0);
		int nums = 0;
		//
		int rowstart = 0;
		int rowend = ImageInput.rows;
		int colstart = 0;
		int colend = ImageInput.cols;
		//
		for (int r = rowstart; r < rowend; r++) {
			const ushort* ptr_ImageInput = ImageInput.ptr<ushort>(r);
			for (int c = colstart; c < colend; c++) {
				hist[ptr_ImageInput[c]] += 1;
				nums += 1;
			}
		}
		//
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < hist.size(); i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
				break;
			}
		}
		ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
		int ThreshLowhardrela = 0, ThreshHighhardrela = 65535;
		if (Polarity == 1) {
			//提白块
			ThreshLowhardrela = ThreshTail;
			ThreshHighhardrela = 65535;
		}
		else {
			//提黑块
			ThreshLowhardrela = 0;
			ThreshHighhardrela = ThreshTail;
		}
		//
		ThresholdTraverve_Tail_128_nomask_16grey(ImageInput, ThreshLowhardrela, ThreshHighhardrela, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	//
	return true;
}



//【private4】固定自动阈值分割
bool InsBlobConnection::thresholdhardauto_nomask(const cv::Mat& ImageInput,
	double TailPercentLeft, double TailPercentRight, int Polarity,
	int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}

	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//
	if (ImageThresh.size() != ImageInput.size() || ImageThresh.type() != ImageInput.type()) {
		ImageThresh = cv::Mat::zeros(ImageInput.size(), CV_8UC1);
	}
	//
	if (this->InputDepth==0) {
		//计算高低阈值
		int ThreshLowTail = -1, ThreshHighTail = -1;
		//vector<int> hist(256, 0);
		float hist[256] = { 0 };
		int nums = 0;
		//
		int rowstart = 0;
		int rowend = ImageInput.rows;
		int colstart = 0;
		int colend = ImageInput.cols;
		//
		for (int r = rowstart; r < rowend; r++) {
			const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
			for (int c = colstart; c < colend; c++) {
				hist[ptr_ImageInput[c]] += 1;
				nums += 1;

			}
		}
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < 256; i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1) {
				break;
			}
		}
		//计算otsu阈值
		//CountIterationThresh/CountOstuThresh
		uchar ThreshAuto = CountOstuThresh_8grey(ImageInput, hist);
		//
		int ThreshLowauto = 0, ThreshHighauto = 255;
		if (Polarity == 1) {
			//提白块
			ThreshLowauto = ThreshAuto;
			ThreshHighauto = 255;
		}
		else {
			//提黑块
			ThreshLowauto = 0;
			ThreshHighauto = ThreshAuto;
		}
		//开始执行固定阈值分割
		ThresholdTraverve_Tail_128_nomask_8grey(ImageInput, ThreshLowauto, ThreshHighauto, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	else {
		//计算高低阈值
		int ThreshLowTail = -1, ThreshHighTail = -1;
		//vector<int> hist(256, 0);
		float hist[65536] = { 0 };
		int nums = 0;
		//
		int rowstart = 0;
		int rowend = ImageInput.rows;
		int colstart = 0;
		int colend = ImageInput.cols;
		//
		for (int r = rowstart; r < rowend; r++) {
			const ushort* ptr_ImageInput = ImageInput.ptr<ushort>(r);
			for (int c = colstart; c < colend; c++) {
				hist[ptr_ImageInput[c]] += 1;
				nums += 1;

			}
		}
		int ThreshLowIndex = int(nums*this->TailPercentLeft);
		int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
		int count = 0;
		for (int i = 0; i < 65536; i++) {
			count += hist[i];
			if (count >= ThreshLowIndex && ThreshLowTail == -1) {
				ThreshLowTail = i;
				continue;
			}
			if (count >= ThreshHighIndex && ThreshHighTail == -1) {
				ThreshHighTail = i;
				continue;
			}
			if (ThreshHighTail != -1 && ThreshLowTail != -1) {
				break;
			}
		}
		//计算otsu阈值
		//CountIterationThresh/CountOstuThresh
		ushort ThreshAuto = CountOstuThresh_16grey(ImageInput, hist);
		//
		int ThreshLowauto = 0, ThreshHighauto = 65535;
		if (Polarity == 1) {
			//提白块
			ThreshLowauto = ThreshAuto;
			ThreshHighauto = 65535;
		}
		else {
			//提黑块
			ThreshLowauto = 0;
			ThreshHighauto = ThreshAuto;
		}
		//开始执行固定阈值分割
		ThresholdTraverve_Tail_128_nomask_16grey(ImageInput, ThreshLowauto, ThreshHighauto, ThreshLowTail, ThreshHighTail,
			GrayFg, GrayBg);
	}
	//
	return true;
}








////////////////////////////////////////////////////自动计算阈值

//【private--计算ostu阈值】
uchar InsBlobConnection::CountOstuThresh_8grey(const cv::Mat& image, float* histogram)
{
	if (image.cols <= 0 || image.rows <= 0) {
		return -1;
	}
	int size = image.cols*image.rows;
	int i;
	unsigned char threshold = 0;                        //阈值
	float variance = 0;                                 //类间方差
	float maxvariance = 0;                              //最大方差
	float k = 0;
	float w1 = 0;                                       //背景像素比例
	float u1 = 0;                                       //背景平均灰度
	float u0 = 0;                                       //图像的平均灰度
	//float histogram[256] = { 0 };                         //直方图
	////
	//for (i = 0; i < size; i++) {
	//	histogram[*(image.data + i)]++;                      //像素直方图
	//}
	//
	for (i = 0; i < 256; i++) {
		histogram[i] /= size;                           //比例直方图
		u0 += histogram[i] * i;                           //计算图像平均灰度
	}
	//
	for (i = 0; i < 256; i++) {
		w1 += histogram[i];                             //背景比例
		k += i * histogram[i];
		u1 = k / w1;                                    //背景平均灰度
		variance = w1 / (1 - w1)*(u1 - u0)*(u1 - u0);           //求方差
		if (variance > maxvariance) {
			maxvariance = variance;
			threshold = i;                              //将最大g相应的i值作为图像的全局阈值
		}
	}

	return threshold;
}



ushort InsBlobConnection::CountOstuThresh_16grey(const cv::Mat& image, float* histogram)
{
	if (image.cols <= 0 || image.rows <= 0) {
		return -1;
	}
	int size = image.cols*image.rows;
	int i;
	unsigned char threshold = 0;                        //阈值
	double variance = 0;                                 //类间方差
	double maxvariance = 0;                              //最大方差
	double k = 0;
	double w1 = 0;                                       //背景像素比例
	double u1 = 0;                                       //背景平均灰度
	double u0 = 0;                                       //图像的平均灰度
	//float histogram[256] = { 0 };                         //直方图
	////
	//for (i = 0; i < size; i++) {
	//	histogram[*(image.data + i)]++;                      //像素直方图
	//}
	//
	for (i = 0; i < 65536; i++) {
		histogram[i] /= size;                           //比例直方图
		u0 += histogram[i] * i;                           //计算图像平均灰度
	}
	//
	for (i = 0; i < 65536; i++) {
		w1 += histogram[i];                             //背景比例
		k += i * histogram[i];
		u1 = k / w1;                                    //背景平均灰度
		variance = w1 / (1 - w1)*(u1 - u0)*(u1 - u0);           //求方差
		if (variance > maxvariance) {
			maxvariance = variance;
			threshold = i;                              //将最大g相应的i值作为图像的全局阈值
		}
	}

	return threshold;
}


//【private--计算迭代阈值】
uchar InsBlobConnection::CountIterationThresh_8grey(const cv::Mat& image)
{
	int width = image.cols;
	int height = image.rows;
	int hisData[256] = { 0 };
	for (int j = 0; j < height; j++)
	{
		const uchar* data = image.ptr<uchar>(j);
		for (int i = 0; i < width; i++)
			hisData[data[i]]++;
	}

	int T0 = 0;
	for (int i = 0; i < 256; i++)
	{
		T0 += i * hisData[i];
	}
	T0 /= width * height;

	int T1 = 0, T2 = 0;
	int num1 = 0, num2 = 0;
	int T = 0;
	while (1)
	{
		for (int i = 0; i < T0 + 1; i++)
		{
			T1 += i * hisData[i];
			num1 += hisData[i];
		}
		if (num1 == 0)
			continue;
		for (int i = T0 + 1; i < 256; i++)
		{
			T2 += i * hisData[i];
			num2 += hisData[i];
		}
		if (num2 == 0)
			continue;

		T = (T1 / num1 + T2 / num2) / 2;

		if (T == T0)
			break;
		else
			T0 = T;
	}

	return T;
}


ushort InsBlobConnection::CountIterationThresh_16grey(const cv::Mat& image)
{
	int width = image.cols;
	int height = image.rows;
	int hisData[65536] = { 0 };
	for (int j = 0; j < height; j++)
	{
		const ushort* data = image.ptr<ushort>(j);
		for (int i = 0; i < width; i++)
			hisData[data[i]]++;
	}

	int T0 = 0;
	for (int i = 0; i < 65536; i++)
	{
		T0 += i * hisData[i];
	}
	T0 /= width * height;

	int T1 = 0, T2 = 0;
	int num1 = 0, num2 = 0;
	int T = 0;
	while (1)
	{
		for (int i = 0; i < T0 + 1; i++)
		{
			T1 += i * hisData[i];
			num1 += hisData[i];
		}
		if (num1 == 0)
			continue;
		for (int i = T0 + 1; i < 65536; i++)
		{
			T2 += i * hisData[i];
			num2 += hisData[i];
		}
		if (num2 == 0)
			continue;

		T = (T1 / num1 + T2 / num2) / 2;

		if (T == T0)
			break;
		else
			T0 = T;
	}

	return T;
}




////////////////////////////////////////////////////遍历


//【private--不支持高低尾--sse遍历】

void InsBlobConnection::ThresholdTraverve_128_8grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut,
	int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg) {

	this->fore_8 = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
	this->foresrli_8 = _mm_srli_epi16(fore_8, 8);
	this->back_8 = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
	this->backsrli_8 = _mm_srli_epi16(back_8, 8);
	this->threshlow_8 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
	this->threshhigh_8 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
	//
	ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(GrayBg));
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, ImageInput.rows); r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c;
		for (c = offset_mask_x; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols) - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + c - offset_mask_x));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_8), threshlow_8), zeros));   //_mm_cmpgt_epi8
			//是否大于高阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_8), threshhigh_8), zeros));
			__m128i result_flag = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//[2-2]前景设为fore，背景设为back
			__m128i p1aL_result = _mm_blendv_epi8(back_8, fore_8, result_flag);
			//[3]前景设为fore，背景设为back，mask外设为back
			__m128i result = _mm_blendv_epi8(back_8, p1aL_result, _mm_slli_epi16(p1aL_mask, 7));
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c - offset_mask_x), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
				}
				else {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}





void InsBlobConnection::ThresholdTraverve_128_16grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut,
	int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg) {

	//
	ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(GrayBg));
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, ImageInput.rows); r++) {
		const ushort* imageinput_data_r = ImageInput.ptr<ushort>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c= offset_mask_x;
		for (; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
				}
				else {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}




//void InsBlobConnection::ThresholdTraverve_128(const Mat& ImageInput, const Mat& ImageMaskCut,
//	int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg) {
//
//	__m256i fore = _mm256_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg,
//		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
//	__m256i foresrli = _mm256_srli_epi16(fore, 8);
//	__m256i back = _mm256_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg,
//		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
//	__m256i backsrli = _mm256_srli_epi16(back, 8);
//	__m256i threshlow = _mm256_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
//		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
//	__m256i threshhigh = _mm256_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
//		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
//	//
//	ImageThresh = Mat(ImageMaskCut.size(), ImageMaskCut.type(), GrayBg);
//	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, ImageInput.rows); r++) {
//		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
//		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
//		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
//		//128,每次处理16个像素
//		int c;
//		for (c = offset_mask_x; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols) - 31; c += 32) {
//			//[1]读入数据(Input和Mask)
//			__m256i p1aL_input = _mm256_loadu_si256((__m256i *)(imageinput_data_r + c));
//			__m256i p1aL_mask = _mm256_loadu_si256((__m256i *)(imagemask_data_r + c - offset_mask_x));
//			//[2]全图阈值分割，前景赋fg，背景赋bg
//			//[2-1]
//			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
//			__m256i result_temp10 = _mm256_sub_epi8(fuone_256_8, _mm256_cmpeq_epi8(_mm256_subs_epi8(_mm256_min_epu8(p1aL_input, threshlow), threshlow), zeros_256));   //_mm_cmpgt_epi8
//			//是否大于高阈值（大于高阈值为255，小于高阈值为0）
//			__m256i result_temp20 = _mm256_sub_epi8(fuone_256_8, _mm256_cmpeq_epi8(_mm256_subs_epi8(_mm256_max_epu8(p1aL_input, threshhigh), threshhigh), zeros_256));
//			__m256i result_flag = _mm256_and_si256(_mm256_sub_epi8(fuone_256_8, result_temp10), _mm256_sub_epi8(fuone_256_8, result_temp20));
//			//[2-2]前景设为fore，背景设为back
//			__m256i p1aL_result = _mm256_blendv_epi8(back, fore, result_flag);
//			//[3]前景设为fore，背景设为back，mask外设为back
//			__m256i result = _mm256_blendv_epi8(back, p1aL_result, _mm256_slli_epi16(p1aL_mask, 7));
//			//[4]保存结果
//			_mm256_storeu_si256((__m256i *)(ptr_ImageThresh_r + c - offset_mask_x), result);
//
//		}
//		//补齐处理图像剩余几列数据
//		for (; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols); c += 1)
//		{
//			if (*(imagemask_data_r + c - offset_mask_x)) {
//				if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
//					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
//				}
//				else {
//					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
//				}
//			}
//			else {
//				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
//			}
//		}
//	}
//}







//【private--支持高低尾--sse遍历】
void InsBlobConnection::ThresholdTraverve_Tail_128_8grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {

	this->fore_8 = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	this->foresrli_8 = _mm_srli_epi16(fore_8, 8);
	this->back_8 = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	this->backsrli_8 = _mm_srli_epi16(back_8, 8);
	//
	__m128i threshlowTail = _mm_set_epi8(ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail); // 16个16位无符号整数
	__m128i threshhighTail = _mm_set_epi8(ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail); // 16个16位无符号整数
	//__m128i thresh = _mm_set_epi8(ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold); // 16个16位无符号整数
	////

	__m128i threshlow_128 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	//
	__m128i threshhigh_128 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(GrayBg));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, height); r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c;
		for (c = offset_mask_x; c < min(offset_mask_x + ImageMaskCut.cols, width) - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + c - offset_mask_x));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否大于低尾阈值并小于高尾阈值
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlowTail), threshlowTail), zeros));   //_mm_cmpgt_epi8
			//是否大于高尾阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhighTail), threshhighTail), zeros));
			__m128i result_flag1 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//是否大于低阈值并且小于高阈值
			__m128i result_temp30 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_128), threshlow_128), zeros));   //_mm_cmpgt_epi8
			__m128i result_temp40 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_128), threshhigh_128), zeros));
			__m128i result_flag2 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp30), _mm_sub_epi8(fuone_128_8, result_temp40));
			//上面两个条件同时满足为前景
			__m128i result_flag = _mm_and_si128(result_flag1, result_flag2);
			//[2-2]前景设为fore，背景设为back
			__m128i p1aL_result = _mm_blendv_epi8(back_8, fore_8, result_flag);
			//[3]前景设为fore，背景设为back，mask外设为back
			__m128i result = _mm_blendv_epi8(back_8, p1aL_result, _mm_slli_epi16(p1aL_mask, 7));
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c - offset_mask_x), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < min(offset_mask_x + ImageMaskCut.cols, width); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) < ThreshLowTail || *(imageinput_data_r + c) > ThreshHighTail) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
				else {
					if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
					}
					else {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
					}
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}



void InsBlobConnection::ThresholdTraverve_Tail_128_16grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {
	//
	ImageThresh = cv::Mat(ImageMaskCut.size(), CV_8UC1, cv::Scalar(GrayBg));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, height); r++) {
		const ushort* imageinput_data_r = ImageInput.ptr<ushort>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c = offset_mask_x;;
		for (; c < min(offset_mask_x + ImageMaskCut.cols, width); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) < ThreshLowTail || *(imageinput_data_r + c) > ThreshHighTail) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
				else {
					if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
					}
					else {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
					}
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}






void InsBlobConnection::ThresholdTraverve_128_nomask_8grey(const cv::Mat& ImageInput,
	int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {

	this->fore_8 = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
	this->foresrli_8 = _mm_srli_epi16(fore_8, 8);
	this->back_8 = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
	this->backsrli_8 = _mm_srli_epi16(back_8, 8);
	this->threshlow_8 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
	this->threshhigh_8 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
	//
	ImageThresh = cv::Mat(ImageInput.size(), CV_8UC1, cv::Scalar(GrayBg));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c;
		for (c = 0; c < width - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_8), threshlow_8), zeros));   //_mm_cmpgt_epi8
			//是否大于高阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_8), threshhigh_8), zeros));
			__m128i result_flag = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//[2-2]前景设为fore，背景设为back
			__m128i result = _mm_blendv_epi8(back_8, fore_8, result_flag);
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < width; c += 1)
		{
			if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
				*(ptr_ImageThresh_r + c) = GrayFg;
			}
			else {
				*(ptr_ImageThresh_r + c) = GrayBg;
			}
		}
	}
}



void InsBlobConnection::ThresholdTraverve_128_nomask_16grey(const cv::Mat& ImageInput,
	int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {
	//
	ImageThresh = cv::Mat(ImageInput.size(), CV_8UC1, GrayBg);
	//
	this->threshlow_16 = _mm_set_epi16(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
	this->threshhigh_16 = _mm_set_epi16(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
	this->fore_8 = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
	this->back_8 = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
	//
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		const ushort* imageinput_data_r = ImageInput.ptr<ushort>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//
		int c=0;
		////一次性处理8个像素
		//for (c = 0; c < width - 15; c += 8) {
		//	//[1]读入数据(Input)
		//	__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
		//	//[2]全图阈值分割，前景赋fg，背景赋bg
		//	//[2-1]
		//	//是否小于低阈值（小于低阈值为255，大于低阈值为0）
		//	__m128i result_temp10 = _mm_shuffle_epi8(_mm_sub_epi16(fuone_128_16, _mm_cmpeq_epi16(_mm_subs_epi16(_mm_min_epu16(p1aL_input, threshlow_16), threshlow_16), zeros)), move_16to8);   //_mm_cmpgt_epi8
		//	//是否大于高阈值（大于高阈值为255，小于高阈值为0）
		//	__m128i result_temp20 = _mm_shuffle_epi8(_mm_sub_epi16(fuone_128_16, _mm_cmpeq_epi16(_mm_subs_epi16(_mm_max_epu16(p1aL_input, threshhigh_16), threshhigh_16), zeros)), move_16to8);
		//	__m128i result_flag = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
		//	//[2-2]前景设为fore，背景设为back
		//	__m128i result = _mm_blendv_epi8(back_8, fore_8, result_flag);
		//	//[4]保存结果
		//	_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c), result);
		//}
		//
		for (; c < width; c += 1)
		{
			if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
				*(ptr_ImageThresh_r + c) = GrayFg;
			}
			else {
				*(ptr_ImageThresh_r + c) = GrayBg;
			}
		}
	}
}





//【private--支持高低尾--sse遍历】
void InsBlobConnection::ThresholdTraverve_Tail_128_nomask_8grey(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {

	this->fore_8 = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	this->foresrli_8 = _mm_srli_epi16(fore_8, 8);
	this->back_8 = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	this->backsrli_8 = _mm_srli_epi16(back_8, 8);
	//
	__m128i threshlowTail = _mm_set_epi8(ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail); // 16个16位无符号整数
	__m128i threshhighTail = _mm_set_epi8(ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail); // 16个16位无符号整数
	////

	__m128i threshlow_128 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	//
	__m128i threshhigh_128 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	//ImageThresh = Mat(ImageInput.size(), CV_8UC1, GrayBg);
	ImageThresh = cv::Mat(ImageInput.size(), CV_8UC1, cv::Scalar(GrayBg));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c;
		for (c = 0; c < width - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否大于低尾阈值并小于高尾阈值
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlowTail), threshlowTail), zeros));   //_mm_cmpgt_epi8
			//是否大于高尾阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhighTail), threshhighTail), zeros));
			__m128i result_flag1 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//是否大于低阈值并且小于高阈值
			__m128i result_temp30 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_128), threshlow_128), zeros));   //_mm_cmpgt_epi8
			__m128i result_temp40 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_128), threshhigh_128), zeros));
			__m128i result_flag2 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp30), _mm_sub_epi8(fuone_128_8, result_temp40));
			//上面两个条件同时满足为前景
			__m128i result_flag = _mm_and_si128(result_flag1, result_flag2);
			//[2-2]前景设为fore，背景设为back
			__m128i result = _mm_blendv_epi8(back_8, fore_8, result_flag);
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < width; c += 1)
		{
			if (imageinput_data_r[c] >= ThreshLow && imageinput_data_r[c] <= ThreshHigh) {
				ptr_ImageThresh_r[c] = GrayFg;
			}
			else {
				ptr_ImageThresh_r[c] = GrayBg;
			}
		}
	}
}

void InsBlobConnection::ThresholdTraverve_Tail_128_nomask_16grey(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {
	//
	ImageThresh = cv::Mat(ImageInput.size(), CV_8UC1, cv::Scalar(GrayBg));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		const ushort* imageinput_data_r = ImageInput.ptr<ushort>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c=0;
		for (; c < width; c += 1)
		{
			if (imageinput_data_r[c] >= ThreshLow && imageinput_data_r[c] <= ThreshHigh) {
				ptr_ImageThresh_r[c] = GrayFg;
			}
			else {
				ptr_ImageThresh_r[c] = GrayBg;
			}
		}
	}
}
