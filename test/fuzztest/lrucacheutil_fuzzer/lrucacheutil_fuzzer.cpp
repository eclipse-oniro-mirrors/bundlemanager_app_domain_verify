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

#include "lrucacheutil_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>

#include "lru_cache_util.h"

namespace OHOS {
namespace AppDomainVerify {
namespace {
constexpr size_t MIN_SIZE = 4;
constexpr size_t MIN_CAP = 1;
constexpr size_t MAX_CAP = 100;
constexpr int32_t MIN_PUTS = 1;
constexpr int32_t MAX_PUTS = 20;
constexpr int32_t MIN_GETS = 1;
constexpr int32_t MAX_GETS = 10;
constexpr size_t MAX_KEY_LEN = 64;
constexpr size_t MAX_VAL_LEN = 128;

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    FuzzedDataProvider fdp(data, size);

    size_t maxCap = fdp.ConsumeIntegralInRange<size_t>(MIN_CAP, MAX_CAP);
    LruCacheUtil<std::string, std::string> cache(maxCap);

    int32_t numPuts = fdp.ConsumeIntegralInRange<int32_t>(MIN_PUTS, MAX_PUTS);
    for (int32_t i = 0; i < numPuts && fdp.remaining_bytes() > 0; i++) {
        std::string key = fdp.ConsumeRandomLengthString(MAX_KEY_LEN);
        std::string value = fdp.ConsumeRandomLengthString(MAX_VAL_LEN);
        cache.Put(key, value);
    }

    int32_t numGets = fdp.ConsumeIntegralInRange<int32_t>(MIN_GETS, MAX_GETS);
    for (int32_t i = 0; i < numGets && fdp.remaining_bytes() > 0; i++) {
        std::string key = fdp.ConsumeRandomLengthString(MAX_KEY_LEN);
        std::string value;
        cache.Get(key, value);
    }

    cache.IsEmpty();

    if (fdp.ConsumeBool()) {
        cache.Clear();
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