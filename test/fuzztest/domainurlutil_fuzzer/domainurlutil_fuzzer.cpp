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

#include "domainurlutil_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <fuzzer/FuzzedDataProvider.h>

#include "domain_url_util.h"

using namespace OHOS::AppDomainVerify;

namespace OHOS {
constexpr size_t MIN_SIZE = 4;

void FuzzIsValidAppDomainVerifyHost(FuzzedDataProvider& fdp)
{
    std::string host = fdp.ConsumeRandomLengthString(256);
    UrlUtil::IsValidAppDomainVerifyHost(host);
}

void FuzzIsValidUrl(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(512);
    UrlUtil::IsValidUrl(url);
}

void FuzzGetHost(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(512);
    UrlUtil::GetHost(url);
}

void FuzzGetScheme(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(512);
    UrlUtil::GetScheme(url);
}

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int choice = fdp.ConsumeIntegralInRange<int>(0, 3);
    switch (choice) {
        case 0:
            FuzzIsValidAppDomainVerifyHost(fdp);
            break;
        case 1:
            FuzzIsValidUrl(fdp);
            break;
        case 2:
            FuzzGetHost(fdp);
            break;
        case 3:
            FuzzGetScheme(fdp);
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
