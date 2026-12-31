// SPDX-FileCopyrightText: Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include "transfer/engine/transfer_engine.hpp"
#include "file_descriptor.hpp"

namespace snapshot::pagebroker {
class RestoreTransactionDescriptor {
 public:
  explicit RestoreTransactionDescriptor(Path staging_directory, FileDescriptor source = FileDescriptor(-1),
      std::shared_ptr<gpu::RemoteExtents> gpu_extents = nullptr);

  const Path& staging_directory() const;
  int source_fd() const
  {
    return source_.get();
  }
  // Null when the GPU data extents are in the source directory.
  const std::shared_ptr<gpu::RemoteExtents>& gpu_extents() const
  {
    return gpu_extents_;
  }

 private:
  Path staging_directory_;
  FileDescriptor source_;
  std::shared_ptr<gpu::RemoteExtents> gpu_extents_;
};
}  // namespace snapshot::pagebroker
