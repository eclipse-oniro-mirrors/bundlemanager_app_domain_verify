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
#include <fuzzer/FuzzedDataProvider.h>
#include <string>

#include "domain_url_util.h"

namespace OHOS {
namespace AppDomainVerify {
namespace {
constexpr size_t MIN_SIZE = 4;
constexpr size_t MAX_HOST_LEN = 256;
constexpr size_t MAX_URL_LEN = 512;
constexpr int32_t CASE_IS_VALID_HOST = 0;
constexpr int32_t CASE_IS_VALID_URL = 1;
constexpr int32_t CASE_GET_HOST = 2;
constexpr int32_t CASE_GET_SCHEME = 3;
constexpr int32_t MAX_CHOICE = 3;

void FuzzIsValidAppDomainVerifyHost(FuzzedDataProvider& fdp)
{
    std::string host = fdp.ConsumeRandomLengthString(MAX_HOST_LEN);
    UrlUtil::IsValidAppDomainVerifyHost(host);
}

void FuzzIsValidUrl(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(MAX_URL_LEN);
    UrlUtil::IsValidUrl(url);
}

void FuzzGetHost(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(MAX_URL_LEN);
    UrlUtil::GetHost(url);
}

void FuzzGetScheme(FuzzedDataProvider& fdp)
{
    std::string url = fdp.ConsumeRandomLengthString(MAX_URL_LEN);
    UrlUtil::GetScheme(url);
}

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    int32_t choice = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_CHOICE);
    switch (choice) {
        case CASE_IS_VALID_HOST:
            FuzzIsValidAppDomainVerifyHost(fdp);
            break;
        case CASE_IS_VALID_URL:
            FuzzIsValidUrl(fdp);
            break;
        case CASE_GET_HOST:
            FuzzGetHost(fdp);
            break;
        case CASE_GET_SCHEME:
            FuzzGetScheme(fdp);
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