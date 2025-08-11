#include "pch.h"
#include "LicensesManager.h"
#include <ss_lm_runtime.h>
#include <nlohmann/json.hpp>
#include <mutex>

#ifdef CHECK_LICENSES
int hexstr_to_bytes(const char* hex, int count, unsigned char* data)
{
    unsigned char temp[2];
    int i, j;

    if (hex == NULL || data == NULL || (int)strlen(hex) > count * 2)
    {
        return 1;
    }

    for (i = 0; i != count; ++i)
    {
        for (j = 0; j != 2; ++j)
        {
            if (hex[2 * i + j] >= '0' && hex[2 * i + j] <= '9')
            {
                temp[j] = hex[2 * i + j] - '0';
            }
            else if (hex[2 * i + j] >= 'A' && hex[2 * i + j] <= 'F')
            {
                temp[j] = hex[2 * i + j] - 'A' + 10;
            }
            else if (hex[2 * i + j] >= 'a' && hex[2 * i + j] <= 'f')
            {
                temp[j] = hex[2 * i + j] - 'a' + 10;
            }
            else
            {
                return 1;
            }
        }

        data[i] = (temp[0] << 4) + temp[1];
    }

    return 0;
}


class LicensesManagerParam {
public:
    static ST_INIT_PARAM init_param_;
    static ST_LOGIN_PARAM login_param_;
    static SLM_HANDLE_INDEX slm_handle_;
};

ST_INIT_PARAM LicensesManagerParam::init_param_ = { 0 };
ST_LOGIN_PARAM LicensesManagerParam::login_param_ = { 0 };
SLM_HANDLE_INDEX LicensesManagerParam::slm_handle_ = 0;
void* LicensesManager::licenses_manager_param = nullptr;
char* LicensesManager::license_info_json_ = nullptr;
const std::string LicensesManager::api_password_ = "47CD509CCF01AE2786BE118326C431E3";
const size_t LicensesManager::license_id_ = 20100301;
size_t LicensesManager::api_password_size_ = 0;
unsigned char* LicensesManager::api_password_bytes_ = nullptr;
std::once_flag LicensesManager::login_flag_;
bool LicensesManager::dongle_present = false;
std::thread LicensesManager::worker_;
bool LicensesManager::stop_ = false;
size_t LicensesManager::remaining_icense_time = 0;

LicensesManager::LicensesManager() {
    try {
        /*if (licenses_manager_param == nullptr) {
            licenses_manager_param = new LicensesManagerParam();
        }
        
        LicensesManagerParam* license_param = reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);*/
        //

        if (LicensesManagerParam::slm_handle_ == 0) {
            std::call_once(login_flag_, [&]() {
                api_password_size_ = api_password_.size();
                api_password_bytes_ = new unsigned char[api_password_size_ / 2];

                LicensesManagerParam::init_param_.version = SLM_CALLBACK_VERSION02;

                LicensesManagerParam::init_param_.pfn = NULL;

                LicensesManagerParam::init_param_.timeout = 0;

                hexstr_to_bytes(api_password_.c_str(), api_password_size_ / 2, api_password_bytes_);
                memcpy(LicensesManagerParam::init_param_.password, api_password_bytes_, api_password_size_ / 2);
                SS_UINT32 ret_ = slm_init(&(LicensesManagerParam::init_param_));

                /*if(SS_OK == ret_)
                {
                    printf("slm_init ok\n");
                }
                else if(SS_ERROR_DEVELOPER_PASSWORD == ret_)
                {
                    printf("slm_init error : 0x%08X(SS_ERROR_DEVELOPER_PASSWORD), Please login to the Virbox Developer Center(https://developer.lm.virbox.com), get the API password, and replace the 'api_password' variable content.\n", ret);
                }
                else
                {
                    printf("slm_init error : 0x%08X\n", ret_);
                }*/

                LicensesManagerParam::login_param_.size = sizeof(ST_LOGIN_PARAM);

                LicensesManagerParam::login_param_.license_id = license_id_;

                LicensesManagerParam::login_param_.login_mode = SLM_LOGIN_MODE_AUTO;

                LicensesManagerParam::login_param_.timeout = 600 * 3;

                ret_ = slm_login(&(LicensesManagerParam::login_param_), STRUCT, &(LicensesManagerParam::slm_handle_), NULL);

                if (SS_OK == ret_) {
                    ret_ = slm_get_info(LicensesManagerParam::slm_handle_, LICENSE_INFO, JSON, &license_info_json_);

                    nlohmann::json license = nlohmann::json::parse(license_info_json_);

                    time_t first_use_time = license["first_use_time"];
                    int span_time = license["span_time"];

                    time_t current_time = std::time(nullptr);
                    time_t end_time = first_use_time + span_time;

                    //remaining_icense_time = std::max((long long)0, end_time - current_time) / (60 * 60 * 24);
                    
                    LicensesManager::keep_alive();
                }
            });
        }
    }
    catch (const std::exception& e) {
        std::string message = std::string("LicensesManager error: ") + e.what();
        std::cerr << message << std::endl;
    }
    catch (...) {
        std::cerr << "LicensesManager error" << std::endl;
    }
}

bool LicensesManager::check_module_exist(int id) {
    try {
        //LicensesManagerParam* license_param = reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);
        //SS_UINT32 ret_ = slm_login(&(LicensesManagerParam::login_param_), STRUCT, &(LicensesManagerParam::slm_handle_), NULL);
        SS_UINT32 ret_ = slm_check_module(LicensesManagerParam::slm_handle_, id);
        if (SS_OK == ret_)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

void LicensesManager::keep_alive_core() {

    try {
        while (!stop_) {
            //LicensesManagerParam* license_param = reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);
            //std::cout << "keep" << std::endl;
            SS_UINT32 ret_ = slm_keep_alive(LicensesManagerParam::slm_handle_);
            if (SS_OK != ret_)
            {
                dongle_present = false;
            }
            else
            {
                dongle_present = true;
            }
            std::this_thread::sleep_for(std::chrono::seconds(600)); //
        }
    }
    catch (...) {
        return;
    }
}

void LicensesManager::keep_alive() {
    try {
        //LicensesManagerParam* license_param = reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);
        if (!worker_.joinable()) {
            worker_ = std::thread(&LicensesManager::keep_alive_core);
        }
    }
    catch (...) {
        return;
    }
}

struct ThreadManager {
    ~ThreadManager() {
        LicensesManager::stop_ = true;
        if (LicensesManager::worker_.joinable()) {
            LicensesManager::worker_.join();
        }
    }
};

static ThreadManager threadManager;

LicensesManager::~LicensesManager() {
    //try {
    //    ////LicensesManagerParam* license_param = reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);
    //    //if (api_password_bytes_) {
    //    //    delete[] api_password_bytes_;
    //    //    api_password_bytes_ = nullptr;
    //    //}

    //    //stop_ = true;
    //    //if (worker_.joinable()) {
    //    //    worker_.join();
    //    //}

    //    //SS_UINT32 ret_ = slm_logout(LicensesManagerParam::slm_handle_);
    //    //slm_cleanup();

    //    //if (licenses_manager_param) {
    //    //    delete reinterpret_cast<LicensesManagerParam*>(licenses_manager_param);
    //    //    licenses_manager_param = nullptr;
    //    //}

    //    //if (license_info_json_) {
    //    //    slm_free(license_info_json_);
    //    //    license_info_json_ = nullptr;
    //    //}
    //}
    //catch (...) {
    //    // TODO
    //}
}

extern "C" INSDONGLE_API RUNTYPE CreateLicensesHandle(LicensesManager * &mModObj) {
    try {
        mModObj = new LicensesManager();
        return RUNTYPE::Success;
    }
    catch (...) {
        mModObj = nullptr;
        return RUNTYPE::Error;
    }
}

extern "C" INSDONGLE_API RUNTYPE CheckModuleExist(LicensesManager * mModObj, int ModuleID, bool& existFlag) {
    try {
        if (mModObj != nullptr) {
            existFlag = mModObj->check_module_exist(ModuleID);
            return RUNTYPE::Success;
        }
        else {
            existFlag = false;
            return RUNTYPE::Error;
        }
    }
    catch (...) {
        existFlag = false;
        return RUNTYPE::Error;
    }
}

extern "C" INSDONGLE_API RUNTYPE GetLicenseRemainingTime(LicensesManager * mModObj, int& Time) {
    try {
        if (mModObj != nullptr) {
            Time = mModObj->remaining_icense_time;
            return RUNTYPE::Success;
        }
        else {
            Time = 0;
            return RUNTYPE::Error;
        }
    }
    catch (...) {
        Time = 0;
        return RUNTYPE::Error;
    }
}

extern "C" INSDONGLE_API RUNTYPE DisposeLicensesHandle(LicensesManager * &mModObj) {
    try {
        if (mModObj != nullptr) {
            delete mModObj;
            mModObj = nullptr;
            return RUNTYPE::Success;
        }
        else {
            return RUNTYPE::Error;
        }
    }
    catch (...) {
        return RUNTYPE::Error;
    }
}
#else
extern "C" INSDONGLE_API RUNTYPE CreateLicensesHandle(LicensesManager * &mModObj) {
    return RUNTYPE::Success;
};

extern "C" INSDONGLE_API RUNTYPE CheckModuleExist(LicensesManager * mModObj, int ModuleID, bool& existFlag) {
    existFlag = true;
    return RUNTYPE::Success;
};

extern "C" INSDONGLE_API RUNTYPE GetLicenseRemainingTime(LicensesManager * mModObj, int& Time) {
    Time = 365;
    return RUNTYPE::Success;
};

extern "C" INSDONGLE_API RUNTYPE DisposeLicensesHandle(LicensesManager * &mModObj) {
    return RUNTYPE::Success;
};
#endif

