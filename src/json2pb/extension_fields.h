// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.

#ifndef BRPC_JSON2PB_EXTENSION_FIELDS_H
#define BRPC_JSON2PB_EXTENSION_FIELDS_H

#include <algorithm>
#include <vector>
#include <google/protobuf/descriptor.h>

namespace json2pb {

// Keep the existing JSON order: declared range order, then field number.
inline void AppendExtensionFields(
        const google::protobuf::Descriptor* descriptor,
        std::vector<const google::protobuf::FieldDescriptor*>* fields) {
    const int nrange = descriptor->extension_range_count();
    if (nrange == 0) {
        return;
    }

    using Field = google::protobuf::FieldDescriptor;
    std::vector<const Field*> extensions;
    descriptor->file()->pool()->FindAllExtensions(descriptor, &extensions);
    if (extensions.empty()) {
        return;
    }
    std::sort(extensions.begin(), extensions.end(),
              [](const Field* a, const Field* b) { return a->number() < b->number(); });
    if (nrange == 1) {
        fields->insert(fields->end(), extensions.begin(), extensions.end());
        return;
    }
    for (int i = 0; i < nrange; ++i) {
        const auto* range = descriptor->extension_range(i);
#if GOOGLE_PROTOBUF_VERSION < 4024000
        const int start = range->start;
        const int end = range->end;
#else
        const int start = range->start_number();
        const int end = range->end_number();
#endif
        auto it = std::lower_bound(extensions.begin(), extensions.end(), start,
                                   [](const Field* f, int n) { return f->number() < n; });
        for (; it != extensions.end() && (*it)->number() < end; ++it) {
            fields->push_back(*it);
        }
    }
}

}  // namespace json2pb
#endif  // BRPC_JSON2PB_EXTENSION_FIELDS_H
