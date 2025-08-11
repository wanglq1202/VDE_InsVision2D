#include "pch.h"
#include"InsBlobConnection.h"




//【1】形状筛选
 //筛选模式：0：选中范围外，1：选中范围内
bool InsBlobConnectionVPro::SelectShape(Features_BlobVPro Param, double Low, double High,int selectpattern) {
	vector<int> SelectIndex;
	//【1】
	if (Param == Features_BlobVPro::Area) {
		if (this->Areas.size() != this->Contours.size()) {
			CountArea();
		}
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = Areas[ContoursSelectindex[i]];
			if (selectpattern!=0) {
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			else {
				if (value < Low || value > High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【2】
	if (Param == Features_BlobVPro::Perimeter) {
		if (this->Perimeters.size() != this->Contours.size()) {
			CountPerimeter();
		}
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = Perimeters[ContoursSelectindex[i]];
			if (selectpattern != 0) {
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			else {
				if (value < Low || value > High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【3】
	if (Param == Features_BlobVPro::NumChildren) {
		if (this->NumChildrens.size() != this->Contours.size()) {
			CountNumChildrens();
		}

		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			int value = NumChildrens[ContoursSelectindex[i]];
			//
			if (selectpattern != 0) {
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			else {
				if (value < Low || value > High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}


	//【4】
	if (Param == Features_BlobVPro::CenterMassX ||
		Param == Features_BlobVPro::CenterMassY) {
		if (this->CenterMassXs.size() != this->Contours.size()) {
			CountCenter();
		}
		//
		if (Param == Features_BlobVPro::CenterMassY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = CenterMassYs[ContoursSelectindex[i]];
				//
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//
		if (Param == Features_BlobVPro::CenterMassX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = CenterMassXs[ContoursSelectindex[i]];
				//
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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

	//【5】
	if (Param == Features_BlobVPro::InertiaX ||
		Param == Features_BlobVPro::InertiaY ||
		Param == Features_BlobVPro::InertiaMin ||
		Param == Features_BlobVPro::InertiaMax ||
		Param == Features_BlobVPro::Elongation) {
		if (this->InertiaXs.size() != this->Contours.size()) {
			CountInertiaFeatures();
		}

		//[5]
		if (Param == Features_BlobVPro::InertiaX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[6]
		if (Param == Features_BlobVPro::InertiaY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[7]
		if (Param == Features_BlobVPro::InertiaMin) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaMins[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[8]
		if (Param == Features_BlobVPro::InertiaMax) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->InertiaMaxs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[9]
		if (Param == Features_BlobVPro::Elongation) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->Elongations[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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

	//【6】
	if (Param == Features_BlobVPro::ACircularity) {
		if (this->ACircularitys.size() != this->Contours.size()) {
			CountCircularity();
		}

		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = ACircularitys[ContoursSelectindex[i]];
			if (selectpattern != 0) {
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			else {
				if (value < Low || value > High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【7】
	if (Param == Features_BlobVPro::ACircularityRMS) {
		if (this->ACircularityRMSs.size() != this->Contours.size()) {
			CountCircularityRMS();
		}
		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			double value = ACircularityRMSs[ContoursSelectindex[i]];
			if (selectpattern != 0) {
				if (value >= Low && value <= High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
			else {
				if (value < Low || value > High) {
					SelectIndex.push_back(ContoursSelectindex[i]);
				}
				else {
					this->IfSelectedContours[ContoursSelectindex[i]] = 0;
				}
			}
		}
		ContoursSelectindex.clear();
		ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
		//
		this->SortContourIndexs = this->ContoursSelectindex;
		return true;
	}
	//【8】
	if (Param == Features_BlobVPro::ImageBoundCenterX ||
		Param == Features_BlobVPro::ImageBoundCenterY ||
		Param == Features_BlobVPro::ImageBoundMinX ||
		Param == Features_BlobVPro::ImageBoundMaxX ||
		Param == Features_BlobVPro::ImageBoundMinY ||
		Param == Features_BlobVPro::ImageBoundMaxY ||
		Param == Features_BlobVPro::ImageBoundWidth ||
		Param == Features_BlobVPro::ImageBoundHeight ||
		Param == Features_BlobVPro::ImageBoundAspect) {
		if (this->ImageBoundingBoxes.size() != this->Contours.size()) {
			CountImageBoundingbox();
		}

		//[17]
		if (Param == Features_BlobVPro::ImageBoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundCenterXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[18]
		if (Param == Features_BlobVPro::ImageBoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundCenterYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[19]
		if (Param == Features_BlobVPro::ImageBoundMinX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMinXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[20]
		if (Param == Features_BlobVPro::ImageBoundMaxX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMaxXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[21]
		if (Param == Features_BlobVPro::ImageBoundMinY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMinYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[22]
		if (Param == Features_BlobVPro::ImageBoundMaxY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundMaxYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[23]
		if (Param == Features_BlobVPro::ImageBoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundWidths[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[24]
		if (Param == Features_BlobVPro::ImageBoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundHeights[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[25]
		if (Param == Features_BlobVPro::ImageBoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->ImageBoundAspects[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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

	//【9】
	if (Param == Features_BlobVPro::MinAreaBoundCenterX ||
		Param == Features_BlobVPro::MinAreaBoundCenterY ||
		Param == Features_BlobVPro::MinAreaBoundWidth ||
		Param == Features_BlobVPro::MinAreaBoundHeight ||
		Param == Features_BlobVPro::MinAreaBoundAspect) {
		if (this->MinAreaBoundingBoxes.size() != this->Contours.size()) {
			CountMinAreaBoundingbox();
		}
		//[11]
		if (Param == Features_BlobVPro::MinAreaBoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->MinAreaBoundCenterXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[12]
		if (Param == Features_BlobVPro::MinAreaBoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->MinAreaBoundCenterYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[13]
		if (Param == Features_BlobVPro::MinAreaBoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->MinAreaBoundWidths[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[14]
		if (Param == Features_BlobVPro::MinAreaBoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->MinAreaBoundHeights[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[15]
		if (Param == Features_BlobVPro::MinAreaBoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->MinAreaBoundAspects[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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
	//【10】
	if (Param == Features_BlobVPro::BoundCenterX ||
		Param == Features_BlobVPro::BoundCenterY ||
		Param == Features_BlobVPro::BoundWidth ||
		Param == Features_BlobVPro::BoundHeight ||
		Param == Features_BlobVPro::BoundAspect) {
		if (this->BoundingBoxes.size() != this->Contours.size()) {
			CountBoundingbox();
		}
		//[11]
		if (Param == Features_BlobVPro::BoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundCenterXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[12]
		if (Param == Features_BlobVPro::BoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundCenterYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[13]
		if (Param == Features_BlobVPro::BoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundWidths[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[14]
		if (Param == Features_BlobVPro::BoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundHeights[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[15]
		if (Param == Features_BlobVPro::BoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->BoundAspects[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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
	//【11】
	if (Param == Features_BlobVPro::Angle ||
		Param == Features_BlobVPro::PrincipalBoundCenterX ||
		Param == Features_BlobVPro::PrincipalBoundCenterY ||
		Param == Features_BlobVPro::PrincipalBoundWidth ||
		Param == Features_BlobVPro::PrincipalBoundHeight ||
		Param == Features_BlobVPro::PrincipalBoundAspect) {
		if (this->PrincipalBoundingBoxes.size() != this->Contours.size()) {
			CountPrincipalBoundingbox();
		}
		//
		if (Param == Features_BlobVPro::Angle) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->Angles[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[11]
		if (Param == Features_BlobVPro::PrincipalBoundCenterX) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->PrincipalBoundCenterXs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[12]
		if (Param == Features_BlobVPro::PrincipalBoundCenterY) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->PrincipalBoundCenterYs[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[13]
		if (Param == Features_BlobVPro::PrincipalBoundWidth) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->PrincipalBoundWidths[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[14]
		if (Param == Features_BlobVPro::PrincipalBoundHeight) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->PrincipalBoundHeights[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[15]
		if (Param == Features_BlobVPro::PrincipalBoundAspect) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				double value = this->PrincipalBoundAspects[ContoursSelectindex[i]];
				if (selectpattern != 0) {
					if (value >= Low && value <= High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (value < Low || value > High) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
			}
			ContoursSelectindex.clear();
			ContoursSelectindex.insert(ContoursSelectindex.end(), SelectIndex.begin(), SelectIndex.end());
			//
			this->SortContourIndexs = this->ContoursSelectindex;
			return true;
		}
		//[16](Low>0):筛选斑点，其他提孔
		if (Param == Features_BlobVPro::ConnectivityLabel) {
			int Flag = (Low>0);
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				if (selectpattern != 0) {
					if (ConnectivityLabels[ContoursSelectindex[i]] == Flag) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
				}
				else {
					if (ConnectivityLabels[ContoursSelectindex[i]] != Flag) {
						SelectIndex.push_back(ContoursSelectindex[i]);
					}
					else {
						this->IfSelectedContours[ContoursSelectindex[i]] = 0;
					}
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




//【2】形状计算
bool InsBlobConnectionVPro::CountShape(Features_BlobVPro Param) {
	//【1】
	if (Param == Features_BlobVPro::Area) {
		if (this->Areas.size() != this->Contours.size()) {
			CountArea();
		}
		return true;
	}
	//【2】
	if (Param == Features_BlobVPro::Perimeter) {
		if (this->Perimeters.size() != this->Contours.size()) {
			CountPerimeter();
		}
		return true;
	}
	//【3】
	if (Param == Features_BlobVPro::NumChildren) {
		if (this->NumChildrens.size() != this->Contours.size()) {
			CountNumChildrens();
		}
		return true;
	}


	//【4】
	if (Param == Features_BlobVPro::CenterMassX ||
		Param == Features_BlobVPro::CenterMassY) {
		if (this->CenterMassXs.size() != this->Contours.size()) {
			CountCenter();
		}
		return true;
	}

	//【5】
	if (Param == Features_BlobVPro::InertiaX ||
		Param == Features_BlobVPro::InertiaY ||
		Param == Features_BlobVPro::InertiaMin ||
		Param == Features_BlobVPro::InertiaMax ||
		Param == Features_BlobVPro::Elongation) {
		if (this->InertiaXs.size() != this->Contours.size()) {
			CountInertiaFeatures();
		}

		return true;
	}

	//【6】
	if (Param == Features_BlobVPro::ACircularity) {
		if (this->ACircularitys.size() != this->Contours.size()) {
			CountCircularity();
		}
		return true;
	}
	//【7】
	if (Param == Features_BlobVPro::ACircularityRMS) {
		if (this->ACircularityRMSs.size() != this->Contours.size()) {
			CountCircularityRMS();
		}
		return true;
	}
	//【8】
	if (Param == Features_BlobVPro::ImageBoundCenterX ||
		Param == Features_BlobVPro::ImageBoundCenterY ||
		Param == Features_BlobVPro::ImageBoundMinX ||
		Param == Features_BlobVPro::ImageBoundMaxX ||
		Param == Features_BlobVPro::ImageBoundMinY ||
		Param == Features_BlobVPro::ImageBoundMaxY ||
		Param == Features_BlobVPro::ImageBoundWidth ||
		Param == Features_BlobVPro::ImageBoundHeight ||
		Param == Features_BlobVPro::ImageBoundAspect) {
		if (this->ImageBoundingBoxes.size() != this->Contours.size()) {
			CountImageBoundingbox();
		}
		return true;
	}
	//【9】
	if (Param == Features_BlobVPro::Angle ||
		Param == Features_BlobVPro::PrincipalBoundCenterX ||
		Param == Features_BlobVPro::PrincipalBoundCenterY ||
		Param == Features_BlobVPro::PrincipalBoundWidth ||
		Param == Features_BlobVPro::PrincipalBoundHeight ||
		Param == Features_BlobVPro::PrincipalBoundAspect) {
		if (this->PrincipalBoundingBoxes.size() != this->Contours.size()) {
			CountPrincipalBoundingbox();
		}
		return true;
	}
	//【6】
	if (Param == Features_BlobVPro::MinAreaBoundCenterX ||
		Param == Features_BlobVPro::MinAreaBoundCenterY ||
		Param == Features_BlobVPro::MinAreaBoundWidth ||
		Param == Features_BlobVPro::MinAreaBoundHeight ||
		Param == Features_BlobVPro::MinAreaBoundAspect) {
		if (this->MinAreaBoundingBoxes.size() != this->Contours.size()) {
			CountMinAreaBoundingbox();
		}
		return true;
	}
	//【11】
	if (Param == Features_BlobVPro::BoundCenterX ||
		Param == Features_BlobVPro::BoundCenterY ||
		Param == Features_BlobVPro::BoundWidth ||
		Param == Features_BlobVPro::BoundHeight ||
		Param == Features_BlobVPro::BoundAspect) {
		if (this->BoundingBoxes.size() != this->Contours.size()) {
			CountBoundingbox();
		}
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


//1:从大到小，0：从小到大
bool InsBlobConnectionVPro::SortShape(Features_BlobVPro Param, int flag) {
	//【1】构建待排序的特征值数组
	vector<double> FeatureValueSelected;
	{
		//[0]
		if (Param == Features_BlobVPro::Area) {
			if (this->Areas.size()==0) {
				this->CountArea();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Areas[ContoursSelectindex[i]]);
			}
		}
		//[1]
		if (Param == Features_BlobVPro::Perimeter) {
			if (this->Perimeters.size() == 0) {
				this->CountPerimeter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Perimeters[ContoursSelectindex[i]]);
			}
		}
		//[2]
		if (Param == Features_BlobVPro::NumChildren) {
			if (this->NumChildrens.size() == 0) {
				this->CountNumChildrens();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->NumChildrens[ContoursSelectindex[i]]);
			}
		}
		//[3]
		if (Param == Features_BlobVPro::CenterMassX) {
			if (this->CenterMassXs.size() == 0) {
				this->CountCenter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassXs[ContoursSelectindex[i]]);
			}
		}
		//[4]
		if (Param == Features_BlobVPro::CenterMassY) {
			if (this->CenterMassYs.size() == 0) {
				this->CountCenter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassYs[ContoursSelectindex[i]]);
			}
		}
		//[5]
		if (Param == Features_BlobVPro::InertiaX) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaXs[ContoursSelectindex[i]]);
			}
		}
		//[6]
		if (Param == Features_BlobVPro::InertiaY) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaYs[ContoursSelectindex[i]]);
			}
		}
		//[7]
		if (Param == Features_BlobVPro::InertiaMin) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMins[ContoursSelectindex[i]]);
			}
		}
		//[8]
		if (Param == Features_BlobVPro::InertiaMax) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMaxs[ContoursSelectindex[i]]);
			}
		}
		//[9]
		if (Param == Features_BlobVPro::Elongation) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Elongations[ContoursSelectindex[i]]);
			}
		}
		//[10]
		if (Param == Features_BlobVPro::Angle) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Angles[ContoursSelectindex[i]]);
			}
		}
		//[11]
		if (Param == Features_BlobVPro::ACircularity) {
			if (this->ACircularitys.size() == 0) {
				this->CountCircularity();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularitys[ContoursSelectindex[i]]);
			}
		}
		//[12]
		if (Param == Features_BlobVPro::ACircularityRMS) {
			if (this->ACircularityRMSs.size() == 0) {
				this->CountCircularityRMS();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularityRMSs[ContoursSelectindex[i]]);
			}
		}
		//[13]
		if (Param == Features_BlobVPro::ImageBoundCenterX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[14]
		if (Param == Features_BlobVPro::ImageBoundCenterY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterYs[ContoursSelectindex[i]]);
			}
		}

		//[15]
		if (Param == Features_BlobVPro::ImageBoundMinX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinXs[ContoursSelectindex[i]]);
			}
		}
		//[16]
		if (Param == Features_BlobVPro::ImageBoundMaxX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxXs[ContoursSelectindex[i]]);
			}
		}

		//[17]
		if (Param == Features_BlobVPro::ImageBoundMinY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinYs[ContoursSelectindex[i]]);
			}
		}
		//[18]
		if (Param == Features_BlobVPro::ImageBoundMaxY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxYs[ContoursSelectindex[i]]);
			}
		}
		//[19]
		if (Param == Features_BlobVPro::ImageBoundWidth) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[20]
		if (Param == Features_BlobVPro::ImageBoundHeight) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[21]
		if (Param == Features_BlobVPro::ImageBoundAspect) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[22]
		if (Param == Features_BlobVPro::BoundCenterX) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[23]
		if (Param == Features_BlobVPro::BoundCenterY) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[24]
		if (Param == Features_BlobVPro::BoundWidth) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[25]
		if (Param == Features_BlobVPro::BoundHeight) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[26]
		if (Param == Features_BlobVPro::BoundAspect) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundAspects
					[ContoursSelectindex[i]]);
			}
		}

		//[27]
		if (Param == Features_BlobVPro::MinAreaBoundCenterX) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[28]
		if (Param == Features_BlobVPro::MinAreaBoundCenterY) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[29]
		if (Param == Features_BlobVPro::MinAreaBoundWidth) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[30]
		if (Param == Features_BlobVPro::MinAreaBoundHeight) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[31]
		if (Param == Features_BlobVPro::MinAreaBoundAspect) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[32]
		if (Param == Features_BlobVPro::PrincipalBoundCenterX) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[33]
		if (Param == Features_BlobVPro::PrincipalBoundCenterY) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[34]
		if (Param == Features_BlobVPro::PrincipalBoundWidth) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[35]
		if (Param == Features_BlobVPro::PrincipalBoundHeight) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[36]
		if (Param == Features_BlobVPro::PrincipalBoundAspect) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[37]
		if (Param == Features_BlobVPro::ConnectivityLabel) {
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ConnectivityLabels[ContoursSelectindex[i]]);
			}
		}
	}
	//【2】对特征值数组进行排序
	vector<int> IndexsTemp;
	if (flag != 0) {
		//从大到小（降序）
		IndexsTemp = sort_indexes_down(FeatureValueSelected);
	}
	else {
		//从小到大（升序）
		IndexsTemp = sort_indexes_up(FeatureValueSelected);
	}
	//【3】结合IfSelected属性获得最终的SortContourIndexs
	this->SortContourIndexs.clear();
	for (int i = 0; i < IndexsTemp.size(); i++) {
		this->SortContourIndexs.push_back(this->ContoursSelectindex[IndexsTemp[i]]);
	}

	return false;

}













