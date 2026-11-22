/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "appdomainverifyparcel_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>

#include "app_verify_base_info.h"
#include "bundle_verify_status_info.h"
#include "message_parcel.h"
#include "securec.h"
#include "skill_uri.h"

namespace OHOS {
namespace AppDomainVerify {
namespace {
constexpr size_t MIN_SIZE = 4;
constexpr size_t MAX_SCHEME_LEN = 32;
constexpr size_t MAX_HOST_LEN = 64;
constexpr size_t MAX_PORT_LEN = 8;
constexpr size_t MAX_PATH_LEN = 128;
constexpr size_t MAX_REGEX_LEN = 64;
constexpr size_t MAX_TYPE_LEN = 32;
constexpr size_t MAX_APP_ID_LEN = 64;
constexpr size_t MAX_BUNDLE_NAME_LEN = 64;
constexpr size_t MAX_FINGERPRINT_LEN = 128;
constexpr size_t MAX_VERIFY_TIME_LEN = 32;
constexpr int32_t MAX_MAP_SIZE = 10;
constexpr int32_t MAX_BUNDLE_MAP_SIZE = 5;
constexpr int32_t MAX_STATUS_VAL = 5;
constexpr int32_t MAX_RETRY_CNT = 10;
constexpr int32_t MIN_PRIORITY_VAL = -100;
constexpr int32_t MAX_PRIORITY_VAL = 100;
constexpr int32_t CASE_SKILL_URI = 0;
constexpr int32_t CASE_VERIFY_RESULT_INFO = 1;
constexpr int32_t CASE_BUNDLE_VERIFY_STATUS_INFO = 2;
constexpr int32_t CASE_APP_VERIFY_BASE_INFO = 3;
constexpr int32_t MAX_CHOICE = 3;

void FuzzSkillUri(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string scheme = fdp.ConsumeRandomLengthString(MAX_SCHEME_LEN);
    std::string host = fdp.ConsumeRandomLengthString(MAX_HOST_LEN);
    std::string port = fdp.ConsumeRandomLengthString(MAX_PORT_LEN);
    std::string path = fdp.ConsumeRandomLengthString(MAX_PATH_LEN);
    std::string pathStartWith = fdp.ConsumeRandomLengthString(MAX_REGEX_LEN);
    std::string pathRegex = fdp.ConsumeRandomLengthString(MAX_REGEX_LEN);
    std::string type = fdp.ConsumeRandomLengthString(MAX_TYPE_LEN);

    parcel.WriteString(scheme);
    parcel.WriteString(host);
    parcel.WriteString(port);
    parcel.WriteString(path);
    parcel.WriteString(pathStartWith);
    parcel.WriteString(pathRegex);
    parcel.WriteString(type);

    parcel.RewindRead(0);
    SkillUri* skillUri = SkillUri::Unmarshalling(parcel);
    if (skillUri != nullptr) {
        MessageParcel outParcel;
        skillUri->Marshalling(outParcel);
        delete skillUri;
        skillUri = nullptr;
    }
}

void FuzzVerifyResultInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string appIdentifier = fdp.ConsumeRandomLengthString(MAX_APP_ID_LEN);
    int32_t mapSize = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_MAP_SIZE);

    parcel.WriteString(appIdentifier);
    parcel.WriteInt32(mapSize);

    for (int32_t i = 0; i < mapSize; i++) {
        std::string host = fdp.ConsumeRandomLengthString(MAX_HOST_LEN);
        int32_t status = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_STATUS_VAL);
        int32_t retryCnt = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RETRY_CNT);
        std::string verifyTime = fdp.ConsumeRandomLengthString(MAX_VERIFY_TIME_LEN);
        int32_t priority = fdp.ConsumeIntegralInRange<int32_t>(MIN_PRIORITY_VAL, MAX_PRIORITY_VAL);

        parcel.WriteString(host);
        parcel.WriteInt32(status);
        parcel.WriteInt32(retryCnt);
        parcel.WriteString(verifyTime);
        parcel.WriteInt32(priority);
    }

    parcel.RewindRead(0);
    VerifyResultInfo* info = VerifyResultInfo::Unmarshalling(parcel);
    if (info != nullptr) {
        MessageParcel outParcel;
        info->Marshalling(outParcel);
        info->Dump();
        delete info;
        info = nullptr;
    }
}

void FuzzBundleVerifyStatusInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    int32_t bundleMapSize = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_BUNDLE_MAP_SIZE);
    parcel.WriteInt32(bundleMapSize);

    for (int32_t i = 0; i < bundleMapSize; i++) {
        std::string bundleName = fdp.ConsumeRandomLengthString(MAX_BUNDLE_NAME_LEN);
        std::string appIdentifier = fdp.ConsumeRandomLengthString(MAX_APP_ID_LEN);
        int32_t hostMapSize = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_BUNDLE_MAP_SIZE);

        parcel.WriteString(bundleName);
        parcel.WriteString(appIdentifier);
        parcel.WriteInt32(hostMapSize);

        for (int32_t j = 0; j < hostMapSize; j++) {
            std::string host = fdp.ConsumeRandomLengthString(MAX_HOST_LEN);
            int32_t status = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_STATUS_VAL);
            int32_t retryCnt = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_RETRY_CNT);
            std::string verifyTime = fdp.ConsumeRandomLengthString(MAX_VERIFY_TIME_LEN);
            int32_t priority = fdp.ConsumeIntegralInRange<int32_t>(MIN_PRIORITY_VAL, MAX_PRIORITY_VAL);

            parcel.WriteString(host);
            parcel.WriteInt32(status);
            parcel.WriteInt32(retryCnt);
            parcel.WriteString(verifyTime);
            parcel.WriteInt32(priority);
        }
    }

    parcel.RewindRead(0);
    BundleVerifyStatusInfo* info = BundleVerifyStatusInfo::Unmarshalling(parcel);
    if (info != nullptr) {
        MessageParcel outParcel;
        info->Marshalling(outParcel);
        delete info;
        info = nullptr;
    }
}

void FuzzAppVerifyBaseInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string appIdentifier = fdp.ConsumeRandomLengthString(MAX_APP_ID_LEN);
    std::string bundleName = fdp.ConsumeRandomLengthString(MAX_BUNDLE_NAME_LEN);
    std::string fingerprint = fdp.ConsumeRandomLengthString(MAX_FINGERPRINT_LEN);

    parcel.WriteString(appIdentifier);
    parcel.WriteString(bundleName);
    parcel.WriteString(fingerprint);

    parcel.RewindRead(0);
    AppVerifyBaseInfo* info = AppVerifyBaseInfo::Unmarshalling(parcel);
    if (info != nullptr) {
        MessageParcel outParcel;
        info->Marshalling(outParcel);
        delete info;
        info = nullptr;
    }
}

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int32_t choice = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CHOICE);
    switch (choice) {
        case CASE_SKILL_URI:
            FuzzSkillUri(fdp);
            break;
        case CASE_VERIFY_RESULT_INFO:
            FuzzVerifyResultInfo(fdp);
            break;
        case CASE_BUNDLE_VERIFY_STATUS_INFO:
            FuzzBundleVerifyStatusInfo(fdp);
            break;
        case CASE_APP_VERIFY_BASE_INFO:
            FuzzAppVerifyBaseInfo(fdp);
            break;
        default:
            break;
    }
    return true;
}
} // namespace
} // namespace AppDomainVerify
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < OHOS::AppDomainVerify::MIN_SIZE) {
        return 0;
    }

    OHOS::AppDomainVerify::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}