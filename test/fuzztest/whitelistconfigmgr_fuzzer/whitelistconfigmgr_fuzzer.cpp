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

#include "whitelistconfigmgr_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <unordered_set>

#include "white_list_config_mgr.h"

namespace OHOS {
namespace AppDomainVerify {
namespace {
constexpr size_t MIN_SIZE = 4;
constexpr size_t MAX_URL_LEN = 256;
constexpr int32_t MAX_WHITELIST_COUNT = 10;
constexpr size_t MAX_WHITE_URL_LEN = 128;

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    WhiteListConfigMgr configMgr;

    std::string url = fdp.ConsumeRandomLengthString(MAX_URL_LEN);
    configMgr.IsInWhiteList(url);

    std::unordered_set<std::string> whiteList;
    int32_t numUrls = fdp.ConsumeIntegralInRange<int32_t>(0, MAX_WHITELIST_COUNT);
    for (int32_t i = 0; i < numUrls && fdp.remaining_bytes() > 0; i++) {
        std::string whiteUrl = fdp.ConsumeRandomLengthString(MAX_WHITE_URL_LEN);
        whiteList.insert(whiteUrl);
    }
    configMgr.UpdateWhiteList(whiteList);

    std::string urlAfter = fdp.ConsumeRandomLengthString(MAX_URL_LEN);
    configMgr.IsInWhiteList(urlAfter);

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