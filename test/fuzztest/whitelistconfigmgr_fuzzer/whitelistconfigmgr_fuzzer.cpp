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
#include <string>
#include <unordered_set>
#include <fuzzer/FuzzedDataProvider.h>

#include "white_list_config_mgr.h"

using namespace OHOS::AppDomainVerify;

namespace OHOS {
constexpr size_t MIN_SIZE = 4;

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    WhiteListConfigMgr configMgr;

    // Fuzz IsInWhiteList
    std::string url = fdp.ConsumeRandomLengthString(256);
    configMgr.IsInWhiteList(url);

    // Fuzz UpdateWhiteList
    std::unordered_set<std::string> whiteList;
    int numUrls = fdp.ConsumeIntegralInRange<int>(0, 10);
    for (int i = 0; i < numUrls && fdp.remaining_bytes() > 0; i++) {
        std::string whiteUrl = fdp.ConsumeRandomLengthString(128);
        whiteList.insert(whiteUrl);
    }
    configMgr.UpdateWhiteList(whiteList);

    // Fuzz IsInWhiteList again after update
    std::string urlAfter = fdp.ConsumeRandomLengthString(256);
    configMgr.IsInWhiteList(urlAfter);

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
