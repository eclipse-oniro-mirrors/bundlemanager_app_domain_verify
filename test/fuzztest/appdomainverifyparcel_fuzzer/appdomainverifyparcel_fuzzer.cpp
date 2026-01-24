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

#include "message_parcel.h"
#include "securec.h"
#include "skill_uri.h"
#include "bundle_verify_status_info.h"
#include "app_verify_base_info.h"

using namespace OHOS::AppDomainVerify;

namespace OHOS {
constexpr size_t MIN_SIZE = 4;

void FuzzSkillUri(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string scheme = fdp.ConsumeRandomLengthString(32);
    std::string host = fdp.ConsumeRandomLengthString(64);
    std::string port = fdp.ConsumeRandomLengthString(8);
    std::string path = fdp.ConsumeRandomLengthString(128);
    std::string pathStartWith = fdp.ConsumeRandomLengthString(64);
    std::string pathRegex = fdp.ConsumeRandomLengthString(64);
    std::string type = fdp.ConsumeRandomLengthString(32);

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
    }
}

void FuzzVerifyResultInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string appIdentifier = fdp.ConsumeRandomLengthString(64);
    int32_t mapSize = fdp.ConsumeIntegralInRange<int32_t>(0, 10);

    parcel.WriteString(appIdentifier);
    parcel.WriteInt32(mapSize);

    for (int32_t i = 0; i < mapSize; i++) {
        std::string host = fdp.ConsumeRandomLengthString(64);
        int32_t status = fdp.ConsumeIntegralInRange<int32_t>(0, 5);
        int32_t retryCnt = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
        std::string verifyTime = fdp.ConsumeRandomLengthString(32);
        int32_t priority = fdp.ConsumeIntegralInRange<int32_t>(-100, 100);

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
    }
}

void FuzzBundleVerifyStatusInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    int32_t bundleMapSize = fdp.ConsumeIntegralInRange<int32_t>(0, 5);
    parcel.WriteInt32(bundleMapSize);

    for (int32_t i = 0; i < bundleMapSize; i++) {
        std::string bundleName = fdp.ConsumeRandomLengthString(64);
        std::string appIdentifier = fdp.ConsumeRandomLengthString(64);
        int32_t hostMapSize = fdp.ConsumeIntegralInRange<int32_t>(0, 5);

        parcel.WriteString(bundleName);
        parcel.WriteString(appIdentifier);
        parcel.WriteInt32(hostMapSize);

        for (int32_t j = 0; j < hostMapSize; j++) {
            std::string host = fdp.ConsumeRandomLengthString(64);
            int32_t status = fdp.ConsumeIntegralInRange<int32_t>(0, 5);
            int32_t retryCnt = fdp.ConsumeIntegralInRange<int32_t>(0, 10);
            std::string verifyTime = fdp.ConsumeRandomLengthString(32);
            int32_t priority = fdp.ConsumeIntegralInRange<int32_t>(-100, 100);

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
    }
}

void FuzzAppVerifyBaseInfo(FuzzedDataProvider& fdp)
{
    MessageParcel parcel;
    std::string appIdentifier = fdp.ConsumeRandomLengthString(64);
    std::string bundleName = fdp.ConsumeRandomLengthString(64);
    std::string fingerprint = fdp.ConsumeRandomLengthString(128);

    parcel.WriteString(appIdentifier);
    parcel.WriteString(bundleName);
    parcel.WriteString(fingerprint);

    parcel.RewindRead(0);
    AppVerifyBaseInfo* info = AppVerifyBaseInfo::Unmarshalling(parcel);
    if (info != nullptr) {
        MessageParcel outParcel;
        info->Marshalling(outParcel);
        delete info;
    }
}

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    // 随机选择一个 Parcelable 结构进行测试
    int choice = fdp.ConsumeIntegralInRange<int>(0, 3);
    switch (choice) {
        case 0:
            FuzzSkillUri(fdp);
            break;
        case 1:
            FuzzVerifyResultInfo(fdp);
            break;
        case 2:
            FuzzBundleVerifyStatusInfo(fdp);
            break;
        case 3:
            FuzzAppVerifyBaseInfo(fdp);
            break;
        default:
            break;
    }
    return true;
}
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < OHOS::MIN_SIZE) {
        return 0;
    }

    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}
