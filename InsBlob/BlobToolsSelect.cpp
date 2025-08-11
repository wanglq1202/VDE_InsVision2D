#include "pch.h"
#include"BlobTools.h"




//【1】形状筛选
bool InsBlob::SelectShape(ParamNames Param, double Low, double High) {
	vector<int> SelectIndex;
	//【0】
	if (Param == ParamNames::Area) {
		CountArea();
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = Areas[ContoursSelectindex[i]];
			if (value >= Low && value) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【1】
	if (Param == ParamNames::Perimeter) {
		CountPerimeter();
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = Perimeters[ContoursSelectindex[i]];
			if (value >= Low && value <= High) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【2】
	if (Param == ParamNames::NumChildren) {
		CountNumChildren();
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			int value = NumChildrens[ContoursSelectindex[i]];
			//
			if (value >= Low && value <= High) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}


	//【3,4】
	if (Param == ParamNames::CenterMassX || 
		Param == ParamNames::CenterMassY) {
		CountCenter();
		//
		if (Param == ParamNames::CenterMassY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = CenterMassYs[ContoursSelectindex[i]];
				if ( value>= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//
		if (Param == ParamNames::CenterMassX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = CenterMassXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		return true;
	}

    //【5,6,7,8,9】
	if (Param == ParamNames::InertiaX ||
		Param == ParamNames::InertiaY || 
		Param == ParamNames::InertiaMin ||
		Param == ParamNames::InertiaMax ||
		Param == ParamNames::Elongation) {
		CountInertiaFeatures();
		//[5]
		if (Param == ParamNames::InertiaX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[6]
		if (Param == ParamNames::InertiaY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaYs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[7]
		if (Param == ParamNames::InertiaMin) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaMins[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[8]
		if (Param == ParamNames::InertiaMax) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaMaxs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[9]
		if (Param == ParamNames::Elongation) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->Elongations[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		return true;
	}

	//【10,11,12,13,14,15】
	if (Param == ParamNames::Angle ||
		Param == ParamNames::BoundCenterX ||
		Param == ParamNames::BoundCenterY ||
		Param == ParamNames::BoundWidth || 
		Param == ParamNames::BoundHeight ||
		Param == ParamNames::BoundAspect) {
		CountSmallestRectangle2();
		//[10]
		if (Param == ParamNames::Angle) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->Angles[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[11]
		if (Param == ParamNames::BoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundCenterXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[12]
		if (Param == ParamNames::BoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundCenterYs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[13]
		if (Param == ParamNames::BoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundWidths[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[14]
		if (Param == ParamNames::BoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundHeights[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[15]
		if (Param == ParamNames::BoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundAspects[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		return true;
	}
	//【16】
	if (Param == ParamNames::ACircularity) {
		CountCircularity();
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = ACircularitys[ContoursSelectindex[i]];
			if (value >= Low && value <= High) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【17】
	if (Param == ParamNames::ACircularityRMS) {
		CountCircularityRMS();
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = ACircularityRMSs[ContoursSelectindex[i]];
			if (value >= Low && value <= High) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【18，19，20，21，22，23，24,25,26】
	if (Param == ParamNames::ImageBoundCenterX || 
		Param == ParamNames::ImageBoundCenterY || 
		Param == ParamNames::ImageBoundMinX || 
		Param == ParamNames::ImageBoundMaxX ||
		Param == ParamNames::ImageBoundMinY || 
		Param == ParamNames::ImageBoundMaxY || 
		Param == ParamNames::ImageBoundWidth || 
		Param == ParamNames::ImageBoundHeight || 
		Param == ParamNames::ImageBoundAspect ) {
		CountSmallestRectangle1();
		//[17]
		if (Param == ParamNames::ImageBoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundCenterXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[18]
		if (Param == ParamNames::ImageBoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundCenterYs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[19]
		if (Param == ImageBoundMinX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMinXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[20]
		if (Param == ImageBoundMaxX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMaxXs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[21]
		if (Param == ImageBoundMinY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMinYs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[22]
		if (Param == ImageBoundMaxY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMaxYs[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[23]
		if (Param == ImageBoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundWidths[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[24]
		if (Param == ImageBoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundHeights[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[25]
		if (Param == ImageBoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundAspects[ContoursSelectindex[i]];
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		return true;
	}
	return true;
}



bool InsBlob::SelectShape(ParamNames Param, bool Flag) {
	vector<int> SelectIndex;
	//[1]
	if (Param == ParamNames::ConnectivityLabel) {
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			if (ConnectivityLabels[ContoursSelectindex[i]] == Flag) {
				SelectIndex.push_back(ContoursSelectindex[i]);
			}
			else {
				this->IfSelectedContours[ContoursSelectindex[i]] = 0;
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	return false;
}



//【2】形状计算
bool InsBlob::CountShape(ParamNames Param) {
	//【0】
	if (Param == ParamNames::Area) {
		CountArea();
		return true;
	}
	//【1】
	if (Param == ParamNames::Perimeter) {
		CountPerimeter();
		return true;
	}
	//【2】
	if (Param == ParamNames::NumChildren) {
		CountNumChildren();
		return true;
	}


	//【3,4】
	if (Param == ParamNames::CenterMassX ||
		Param == ParamNames::CenterMassY) {
		CountCenter();
		return true;

	}

	//【5,6,7,8,9】
	if (Param == ParamNames::InertiaX ||
		Param == ParamNames::InertiaY ||
		Param == ParamNames::InertiaMin ||
		Param == ParamNames::InertiaMax ||
		Param == ParamNames::Elongation) {
		CountInertiaFeatures();
		return true;
	}

	//【10,11,12,13,14,15】
	if (Param == ParamNames::Angle ||
		Param == ParamNames::BoundCenterX ||
		Param == ParamNames::BoundCenterY ||
		Param == ParamNames::BoundWidth ||
		Param == ParamNames::BoundHeight ||
		Param == ParamNames::BoundAspect) {
		CountSmallestRectangle2();
		return true;
	}
	//【16】
	if (Param == ParamNames::ACircularity) {
		CountCircularity();
		return true;
	}
	//【17】
	if (Param == ParamNames::ACircularityRMS) {
		CountCircularityRMS();
		return true;
	}
	//【18，19，20，21，22，23，24,25,26】
	if (Param == ParamNames::ImageBoundCenterX ||
		Param == ParamNames::ImageBoundCenterY ||
		Param == ParamNames::ImageBoundMinX ||
		Param == ParamNames::ImageBoundMaxX ||
		Param == ParamNames::ImageBoundMinY ||
		Param == ParamNames::ImageBoundMaxY ||
		Param == ParamNames::ImageBoundWidth ||
		Param == ParamNames::ImageBoundHeight ||
		Param == ParamNames::ImageBoundAspect) {
		CountSmallestRectangle1();
		return true;
	}
	//【27】
	if (Param == ParamNames::ConnectivityLabel) {
		return true;
	}
	return true;
}




//【3】形状排序
//降序
template <typename T>
vector<int> sort_indexes_down(vector<T> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] > v[i2]; });
	return idx;
}

//升序
template <typename T>
vector<int> sort_indexes_up(vector<T> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });
	return idx;
}



bool InsBlob::SortShape(ParamNames Param,int flag) {
	//【1】构建待排序的特征值数组
	vector<double> FeatureValueSelected;
	{
		//[0]
		if (Param == ParamNames::Area) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Areas[ContoursSelectindex[i]]);
			}
		}
		//[1]
		if (Param == ParamNames::Perimeter) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Perimeters[ContoursSelectindex[i]]);
			}
		}
		//[2]
		if (Param == ParamNames::NumChildren) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->NumChildrens[ContoursSelectindex[i]]);
			}
		}
		//[3]
		if (Param == ParamNames::CenterMassX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassXs[ContoursSelectindex[i]]);
			}
		}
		//[4]
		if (Param == ParamNames::CenterMassY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassYs[ContoursSelectindex[i]]);
			}
		}
		//[5]
		if (Param == ParamNames::InertiaX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaXs[ContoursSelectindex[i]]);
			}
		}
		//[6]
		if (Param == ParamNames::InertiaY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaYs[ContoursSelectindex[i]]);
			}
		}
		//[7]
		if (Param == ParamNames::InertiaMin) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMins[ContoursSelectindex[i]]);
			}
		}
		//[8]
		if (Param == ParamNames::InertiaMax) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMaxs[ContoursSelectindex[i]]);
			}
		}
		//[9]
		if (Param == ParamNames::Elongation) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Elongations[ContoursSelectindex[i]]);
			}
		}
		//[10]
		if (Param == ParamNames::Angle) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Angles[ContoursSelectindex[i]]);
			}
		}
		//[11]
		if (Param == ParamNames::ACircularity) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularitys[ContoursSelectindex[i]]);
			}
		}
		//[12]
		if (Param == ParamNames::ACircularityRMS) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularityRMSs[ContoursSelectindex[i]]);
			}
		}
		//[13]
		if (Param == ParamNames::ImageBoundCenterX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[14]
		if (Param == ParamNames::ImageBoundCenterY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterYs[ContoursSelectindex[i]]);
			}
		}

		//[15]
		if (Param == ParamNames::ImageBoundMinX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinXs[ContoursSelectindex[i]]);
			}
		}
		//[16]
		if (Param == ParamNames::ImageBoundMaxX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxXs[ContoursSelectindex[i]]);
			}
		}

		//[17]
		if (Param == ParamNames::ImageBoundMinY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinYs[ContoursSelectindex[i]]);
			}
		}
		//[18]
		if (Param == ParamNames::ImageBoundMaxY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxYs[ContoursSelectindex[i]]);
			}
		}
		//[19]
		if (Param == ParamNames::ImageBoundWidth) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[20]
		if (Param == ParamNames::ImageBoundHeight) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[21]
		if (Param == ParamNames::ImageBoundAspect) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[22]
		if (Param == ParamNames::BoundCenterX) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[23]
		if (Param == ParamNames::BoundCenterY) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[24]
		if (Param == ParamNames::BoundWidth) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[25]
		if (Param == ParamNames::BoundHeight) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[26]
		if (Param == ParamNames::BoundAspect) {
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundAspects
					[ContoursSelectindex[i]]);
			}
		}
	}
	//【2】对特征值数组进行排序
	vector<int> IndexsTemp;
	if (flag!=0) {
		//从大到小（降序）
		IndexsTemp = sort_indexes_down(FeatureValueSelected);
	}
	else {
		//从小到大（升序）
		IndexsTemp = sort_indexes_up(FeatureValueSelected);
	}
	//【3】结合IfSelected属性获得最终的SortContourIndexs
	this->SortContourIndexs.clear();
	for (int i = 0; i < IndexsTemp.size();i++) {
		this->SortContourIndexs.push_back(this->ContoursSelectindex[IndexsTemp[i]]);
	}

	return false;

}

















//【3】获取筛选后的轮廓（只调用SelectShape修改的是筛选到的轮廓索引，需要补充调用这个函数才会修改筛选后的轮廓本身）
bool InsBlob::GetSelectedContours() {
	ContoursSelect.clear();
	//
	if (ContoursSelectindex.size() < 1) {
		return false;
	}
	//
	for (int i = 0; i < ContoursSelectindex.size(); i++) {
		ContoursSelect.push_back(Contours[ContoursSelectindex[i]]);
	}
	return true;
}





//【4】根据给出的一点，返回当前点所在轮廓合集的索引
int InsBlob::FindContourIndex(cv::Point p) {
	if (Contours.size() < 1) {
		return -1;
	}
	for (int i = 0; i < Contours.size(); i++) {
		if (find(Contours[i].begin(), Contours[i].end(), p) != Contours[i].end()) {
			return i;
		}
	}
	return -1;
}





