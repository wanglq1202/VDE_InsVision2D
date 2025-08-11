#include "pch.h"
#include"InsBlobConnection.h"




//【1】形状筛选
 //筛选模式：0：选中范围外，1：选中范围内
bool InsBlobConnection::SelectShape(Features_Blob Param, double Low, double High,int selectpattern) {
	vector<int> SelectIndex;
	//【1】
	if (Param == Features_Blob::Area) {
		if (this->Areas.size() != this->connectionsMinAreaConfine.size()) {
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
	if (Param == Features_Blob::Perimeter) {
		if (this->Perimeters.size() != this->connectionsMinAreaConfine.size()) {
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
	if (Param == Features_Blob::NumHoles) {
		if (this->NumHoles.size() != this->connectionsMinAreaConfine.size()) {
			CountNumHoles();
		}

		//
		for (int i = 0; i < ContoursSelectindex.size(); i++) {
			int value = NumHoles[ContoursSelectindex[i]];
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
	if (Param == Features_Blob::CenterMassX ||
		Param == Features_Blob::CenterMassY) {
		if (this->CenterMassXs.size() != this->connectionsMinAreaConfine.size()) {
			CountCenter();
		}
		//
		if (Param == Features_Blob::CenterMassY) {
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
		if (Param == Features_Blob::CenterMassX) {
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
	if (Param == Features_Blob::InertiaX ||
		Param == Features_Blob::InertiaY ||
		Param == Features_Blob::InertiaMin ||
		Param == Features_Blob::InertiaMax ||
		Param == Features_Blob::Elongation) {
		if (this->InertiaXs.size() != this->connectionsMinAreaConfine.size()) {
			CountInertiaFeatures();
		}

		//[5]
		if (Param == Features_Blob::InertiaX) {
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
		if (Param == Features_Blob::InertiaY) {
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
		if (Param == Features_Blob::InertiaMin) {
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
		if (Param == Features_Blob::InertiaMax) {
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
		if (Param == Features_Blob::Elongation) {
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
	if (Param == Features_Blob::ACircularity) {
		if (this->ACircularitys.size() != this->connectionsMinAreaConfine.size()) {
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
	if (Param == Features_Blob::ACircularityRMS) {
		if (this->ACircularityRMSs.size() != this->connectionsMinAreaConfine.size()) {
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
	if (Param == Features_Blob::ImageBoundCenterX ||
		Param == Features_Blob::ImageBoundCenterY ||
		Param == Features_Blob::ImageBoundMinX ||
		Param == Features_Blob::ImageBoundMaxX ||
		Param == Features_Blob::ImageBoundMinY ||
		Param == Features_Blob::ImageBoundMaxY ||
		Param == Features_Blob::ImageBoundWidth ||
		Param == Features_Blob::ImageBoundHeight ||
		Param == Features_Blob::ImageBoundAspect) {
		if (this->ImageBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountImageBoundingbox();
		}

		//[17]
		if (Param == Features_Blob::ImageBoundCenterX) {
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
		if (Param == Features_Blob::ImageBoundCenterY) {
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
		if (Param == Features_Blob::ImageBoundMinX) {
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
		if (Param == Features_Blob::ImageBoundMaxX) {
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
		if (Param == Features_Blob::ImageBoundMinY) {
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
		if (Param == Features_Blob::ImageBoundMaxY) {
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
		if (Param == Features_Blob::ImageBoundWidth) {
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
		if (Param == Features_Blob::ImageBoundHeight) {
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
		if (Param == Features_Blob::ImageBoundAspect) {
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
	if (Param == Features_Blob::MinAreaBoundCenterX ||
		Param == Features_Blob::MinAreaBoundCenterY ||
		Param == Features_Blob::MinAreaBoundWidth ||
		Param == Features_Blob::MinAreaBoundHeight ||
		Param == Features_Blob::MinAreaBoundAspect) {
		if (this->MinAreaBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountMinAreaBoundingbox();
		}
		//[11]
		if (Param == Features_Blob::MinAreaBoundCenterX) {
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
		if (Param == Features_Blob::MinAreaBoundCenterY) {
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
		if (Param == Features_Blob::MinAreaBoundWidth) {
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
		if (Param == Features_Blob::MinAreaBoundHeight) {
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
		if (Param == Features_Blob::MinAreaBoundAspect) {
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
	if (Param == Features_Blob::BoundCenterX ||
		Param == Features_Blob::BoundCenterY ||
		Param == Features_Blob::BoundWidth ||
		Param == Features_Blob::BoundHeight ||
		Param == Features_Blob::BoundAspect) {
		if (this->BoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountBoundingbox();
		}
		//[11]
		if (Param == Features_Blob::BoundCenterX) {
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
		if (Param == Features_Blob::BoundCenterY) {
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
		if (Param == Features_Blob::BoundWidth) {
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
		if (Param == Features_Blob::BoundHeight) {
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
		if (Param == Features_Blob::BoundAspect) {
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
	if (Param == Features_Blob::Angle ||
		Param == Features_Blob::PrincipalBoundCenterX ||
		Param == Features_Blob::PrincipalBoundCenterY ||
		Param == Features_Blob::PrincipalBoundWidth ||
		Param == Features_Blob::PrincipalBoundHeight ||
		Param == Features_Blob::PrincipalBoundAspect) {
		if (this->PrincipalBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountPrincipalBoundingbox();
		}
		//
		if (Param == Features_Blob::Angle) {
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
		if (Param == Features_Blob::PrincipalBoundCenterX) {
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
		if (Param == Features_Blob::PrincipalBoundCenterY) {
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
		if (Param == Features_Blob::PrincipalBoundWidth) {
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
		if (Param == Features_Blob::PrincipalBoundHeight) {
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
		if (Param == Features_Blob::PrincipalBoundAspect) {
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
		return true;
	}
	return true;
}




//【2】形状计算
bool InsBlobConnection::CountShape(Features_Blob Param) {
	//【1】
	if (Param == Features_Blob::Area) {
		if (this->Areas.size() != this->connectionsMinAreaConfine.size()) {
			CountArea();
		}
		return true;
	}
	//【2】
	if (Param == Features_Blob::Perimeter) {
		if (this->Perimeters.size() != this->connectionsMinAreaConfine.size()) {
			CountPerimeter();
		}
		return true;
	}
	//【3】
	if (Param == Features_Blob::NumHoles) {
		if (this->NumHoles.size() != this->connectionsMinAreaConfine.size()) {
			CountNumHoles();
		}
		return true;
	}


	//【4】
	if (Param == Features_Blob::CenterMassX ||
		Param == Features_Blob::CenterMassY) {
		if (this->CenterMassXs.size() != this->connectionsMinAreaConfine.size()) {
			CountCenter();
		}
		return true;
	}

	//【5】
	if (Param == Features_Blob::InertiaX ||
		Param == Features_Blob::InertiaY ||
		Param == Features_Blob::InertiaMin ||
		Param == Features_Blob::InertiaMax ||
		Param == Features_Blob::Elongation) {
		if (this->InertiaXs.size() != this->connectionsMinAreaConfine.size()) {
			CountInertiaFeatures();
		}

		return true;
	}

	//【6】
	if (Param == Features_Blob::ACircularity) {
		if (this->ACircularitys.size() != this->connectionsMinAreaConfine.size()) {
			CountCircularity();
		}
		return true;
	}
	//【7】
	if (Param == Features_Blob::ACircularityRMS) {
		if (this->ACircularityRMSs.size() != this->connectionsMinAreaConfine.size()) {
			CountCircularityRMS();
		}
		return true;
	}
	//【8】
	if (Param == Features_Blob::ImageBoundCenterX ||
		Param == Features_Blob::ImageBoundCenterY ||
		Param == Features_Blob::ImageBoundMinX ||
		Param == Features_Blob::ImageBoundMaxX ||
		Param == Features_Blob::ImageBoundMinY ||
		Param == Features_Blob::ImageBoundMaxY ||
		Param == Features_Blob::ImageBoundWidth ||
		Param == Features_Blob::ImageBoundHeight ||
		Param == Features_Blob::ImageBoundAspect) {
		if (this->ImageBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountImageBoundingbox();
		}
		return true;
	}
	//【9】
	if (Param == Features_Blob::Angle || 
		Param == Features_Blob::PrincipalBoundCenterX ||
		Param == Features_Blob::PrincipalBoundCenterY ||
		Param == Features_Blob::PrincipalBoundWidth ||
		Param == Features_Blob::PrincipalBoundHeight ||
		Param == Features_Blob::PrincipalBoundAspect) {
		if (this->PrincipalBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountPrincipalBoundingbox();
		}
		return true;
	}
	//【6】
	if (Param == Features_Blob::MinAreaBoundCenterX ||
		Param == Features_Blob::MinAreaBoundCenterY ||
		Param == Features_Blob::MinAreaBoundWidth ||
		Param == Features_Blob::MinAreaBoundHeight ||
		Param == Features_Blob::MinAreaBoundAspect) {
		if (this->MinAreaBoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
			CountMinAreaBoundingbox();
		}
		return true;
	}
	//【11】
	if (Param == Features_Blob::BoundCenterX ||
		Param == Features_Blob::BoundCenterY ||
		Param == Features_Blob::BoundWidth ||
		Param == Features_Blob::BoundHeight ||
		Param == Features_Blob::BoundAspect) {
		if (this->BoundingBoxes.size() != this->connectionsMinAreaConfine.size()) {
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
bool InsBlobConnection::SortShape(Features_Blob Param, int flag) {
	//【1】构建待排序的特征值数组
	vector<double> FeatureValueSelected;
	{
		//[0]
		if (Param == Features_Blob::Area) {
			if (this->Areas.size()==0) {
				this->CountArea();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Areas[ContoursSelectindex[i]]);
			}
		}
		//[1]
		if (Param == Features_Blob::Perimeter) {
			if (this->Perimeters.size() == 0) {
				this->CountPerimeter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Perimeters[ContoursSelectindex[i]]);
			}
		}
		//[2]
		if (Param == Features_Blob::NumHoles) {
			if (this->NumHoles.size() == 0) {
				this->CountNumHoles();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->NumHoles[ContoursSelectindex[i]]);
			}
		}
		//[3]
		if (Param == Features_Blob::CenterMassX) {
			if (this->CenterMassXs.size() == 0) {
				this->CountCenter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassXs[ContoursSelectindex[i]]);
			}
		}
		//[4]
		if (Param == Features_Blob::CenterMassY) {
			if (this->CenterMassYs.size() == 0) {
				this->CountCenter();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->CenterMassYs[ContoursSelectindex[i]]);
			}
		}
		//[5]
		if (Param == Features_Blob::InertiaX) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaXs[ContoursSelectindex[i]]);
			}
		}
		//[6]
		if (Param == Features_Blob::InertiaY) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaYs[ContoursSelectindex[i]]);
			}
		}
		//[7]
		if (Param == Features_Blob::InertiaMin) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMins[ContoursSelectindex[i]]);
			}
		}
		//[8]
		if (Param == Features_Blob::InertiaMax) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->InertiaMaxs[ContoursSelectindex[i]]);
			}
		}
		//[9]
		if (Param == Features_Blob::Elongation) {
			if (this->InertiaXs.size() == 0) {
				this->CountInertiaFeatures();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Elongations[ContoursSelectindex[i]]);
			}
		}
		//[10]
		if (Param == Features_Blob::Angle) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->Angles[ContoursSelectindex[i]]);
			}
		}
		//[11]
		if (Param == Features_Blob::ACircularity) {
			if (this->ACircularitys.size() == 0) {
				this->CountCircularity();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularitys[ContoursSelectindex[i]]);
			}
		}
		//[12]
		if (Param == Features_Blob::ACircularityRMS) {
			if (this->ACircularityRMSs.size() == 0) {
				this->CountCircularityRMS();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ACircularityRMSs[ContoursSelectindex[i]]);
			}
		}
		//[13]
		if (Param == Features_Blob::ImageBoundCenterX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[14]
		if (Param == Features_Blob::ImageBoundCenterY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundCenterYs[ContoursSelectindex[i]]);
			}
		}

		//[15]
		if (Param == Features_Blob::ImageBoundMinX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinXs[ContoursSelectindex[i]]);
			}
		}
		//[16]
		if (Param == Features_Blob::ImageBoundMaxX) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxXs[ContoursSelectindex[i]]);
			}
		}

		//[17]
		if (Param == Features_Blob::ImageBoundMinY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMinYs[ContoursSelectindex[i]]);
			}
		}
		//[18]
		if (Param == Features_Blob::ImageBoundMaxY) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundMaxYs[ContoursSelectindex[i]]);
			}
		}
		//[19]
		if (Param == Features_Blob::ImageBoundWidth) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[20]
		if (Param == Features_Blob::ImageBoundHeight) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[21]
		if (Param == Features_Blob::ImageBoundAspect) {
			if (this->ImageBoundingBoxes.size() == 0) {
				this->CountImageBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->ImageBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[22]
		if (Param == Features_Blob::BoundCenterX) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[23]
		if (Param == Features_Blob::BoundCenterY) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[24]
		if (Param == Features_Blob::BoundWidth) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[25]
		if (Param == Features_Blob::BoundHeight) {
			if (this->BoundingBoxes.size() == 0) {
				this->CountBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->BoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[26]
		if (Param == Features_Blob::BoundAspect) {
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
		if (Param == Features_Blob::MinAreaBoundCenterX) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[28]
		if (Param == Features_Blob::MinAreaBoundCenterY) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[29]
		if (Param == Features_Blob::MinAreaBoundWidth) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[30]
		if (Param == Features_Blob::MinAreaBoundHeight) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[31]
		if (Param == Features_Blob::MinAreaBoundAspect) {
			if (this->MinAreaBoundingBoxes.size() == 0) {
				this->CountMinAreaBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->MinAreaBoundAspects[ContoursSelectindex[i]]);
			}
		}
		//[32]
		if (Param == Features_Blob::PrincipalBoundCenterX) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundCenterXs[ContoursSelectindex[i]]);
			}
		}
		//[33]
		if (Param == Features_Blob::PrincipalBoundCenterY) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundCenterYs[ContoursSelectindex[i]]);
			}
		}
		//[34]
		if (Param == Features_Blob::PrincipalBoundWidth) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundWidths[ContoursSelectindex[i]]);
			}
		}
		//[35]
		if (Param == Features_Blob::PrincipalBoundHeight) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundHeights[ContoursSelectindex[i]]);
			}
		}
		//[36]
		if (Param == Features_Blob::PrincipalBoundAspect) {
			if (this->PrincipalBoundingBoxes.size() == 0) {
				this->CountPrincipalBoundingbox();
			}
			//
			for (int i = 0; i < ContoursSelectindex.size(); i++) {
				FeatureValueSelected.push_back(this->PrincipalBoundAspects[ContoursSelectindex[i]]);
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

















//【3】获取筛选后的轮廓（只调用SelectShape修改的是筛选到的轮廓索引，需要补充调用这个函数才会修改筛选后的轮廓本身）
bool InsBlobConnection::GetSelectedContours() {
	ContoursSelect.clear();
	//
	if (ContoursSelectindex.size() < 1) {
		return false;
	}
	//
	for (int i = 0; i < ContoursSelectindex.size(); i++) {
		ContoursSelect.push_back(this->contoursMinAreaConfine[ContoursSelectindex[i]]);
	}
	return true;
}






