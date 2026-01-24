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
#include <string>
#include <fuzzer/FuzzedDataProvider.h>

#include "domain_verifier.h"
#include "app_verify_base_info.h"

using namespace OHOS::AppDomainVerify;
using namespace OHOS::NetStack::HttpClient;

namespace OHOS {
constexpr size_t MIN_SIZE = 4;

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    // Create random response code
    int32_t codeValue = fdp.ConsumeIntegralInRange<int32_t>(100, 600);
    ResponseCode responseCode = static_cast<ResponseCode>(codeValue);

    // Create random asset json string
    std::string assetJsonStr = fdp.ConsumeRandomLengthString(1024);

    // Create AppVerifyBaseInfo
    AppVerifyBaseInfo appVerifyBaseInfo;
    appVerifyBaseInfo.appIdentifier = fdp.ConsumeRandomLengthString(64);
    appVerifyBaseInfo.bundleName = fdp.ConsumeRandomLengthString(64);
    appVerifyBaseInfo.fingerprint = fdp.ConsumeRandomLengthString(128);

    // Fuzz VerifyHost
    DomainVerifier::VerifyHost(responseCode, assetJsonStr, appVerifyBaseInfo);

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
