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

#include "domainverifier_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>

#include "app_verify_base_info.h"
#include "domain_verifier.h"

namespace OHOS {
namespace AppDomainVerify {
namespace {
constexpr size_t MIN_SIZE = 4;
constexpr int32_t MIN_HTTP_CODE = 100;
constexpr int32_t MAX_HTTP_CODE = 600;
constexpr size_t MAX_JSON_LEN = 1024;
constexpr size_t MAX_APP_ID_LEN = 64;
constexpr size_t MAX_BUNDLE_NAME_LEN = 64;
constexpr size_t MAX_FINGERPRINT_LEN = 128;

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int32_t codeValue = fdp.ConsumeIntegralInRange<int32_t>(MIN_HTTP_CODE, MAX_HTTP_CODE);
    OHOS::NetStack::HttpClient::ResponseCode responseCode =
        static_cast<OHOS::NetStack::HttpClient::ResponseCode>(codeValue);

    std::string assetJsonStr = fdp.ConsumeRandomLengthString(MAX_JSON_LEN);

    AppVerifyBaseInfo appVerifyBaseInfo;
    appVerifyBaseInfo.appIdentifier = fdp.ConsumeRandomLengthString(MAX_APP_ID_LEN);
    appVerifyBaseInfo.bundleName = fdp.ConsumeRandomLengthString(MAX_BUNDLE_NAME_LEN);
    appVerifyBaseInfo.fingerprint = fdp.ConsumeRandomLengthString(MAX_FINGERPRINT_LEN);

    DomainVerifier::VerifyHost(responseCode, assetJsonStr, appVerifyBaseInfo);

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