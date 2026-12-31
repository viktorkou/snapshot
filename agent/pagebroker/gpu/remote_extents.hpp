// SPDX-FileCopyrightText: Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>

#include "cancellation.hpp"

namespace snapshot::pagebroker::gpu {
// One GPU data extent and the device memory that CustomStorage prepared for it.
struct RemoteExtent {
  std::string filename;
  // CUDA ordinal. The address is valid in the primary context of this device.
  int device = 0;
  std::uintptr_t address = 0;
  std::size_t size = 0;
};

// GPU data extents that a restore left in the store instead of staging them.
class RemoteExtents {
 public:
  virtual ~RemoteExtents() = default;
  // Stored size of the extent of a captured process, if the store has it.
  virtual std::optional<std::size_t> Size(std::uint32_t captured_pid, const std::string& filename) const = 0;
  // Keeps the reader open between the Read calls of one GPU operation.
  virtual std::shared_ptr<void> Hold() = 0;
  // Fills every extent. Returns or throws only after the device copies drain.
  virtual void Read(std::uint32_t captured_pid, std::span<const RemoteExtent> extents,
                    const Cancellation& cancellation) = 0;
};
}  // namespace snapshot::pagebroker::gpu
