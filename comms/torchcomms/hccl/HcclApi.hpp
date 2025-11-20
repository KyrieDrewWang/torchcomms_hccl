// Copyright (c) Meta Platforms, Inc. and affiliates.
#pragma once

#include <hccl/hccl.h>  // 华为HCCL头文件

namespace torch {
namespace comms {

// 基础类型映射
using HcclComm = hcclComm_t;
using HcclUniqueId = hcclRootInfo;
using HcclConfig = hcclConfig_t;
using HcclDataType = hcclDataType_t;
using HcclRedOp = hcclReduceOp_t;
using HcclResult = HcclResult;

// 流类型适配
using aclrtStream = aclrtStream;  // 昇腾异步流

// /usr/local/Ascend/ascend-toolkit/latest/hccl/lib64/libhccl.so

class HcclApi {
public:
    virtual ~HcclApi() = default;

    // ==== 核心接口 ====
    // 错误处理
    virtual const char* getErrorString(HcclResult result) = 0;

    // 通信管理
    virtual HcclResult commInitRank(
        HcclComm* comm,
        int nranks,
        HcclUniqueId commId,
        int rank,
        HcclConfig* config) = 0;

    virtual HcclResult commDestroy(HcclComm comm) = 0;

    // 集合操作
    virtual HcclResult allReduce(
        const void* sendbuff,
        void* recvbuff,
        size_t count,
        HcclDataType datatype,
        HcclRedOp op,
        HcclComm comm,
        aclrtStream stream) = 0;

    // ==== 昇腾特有扩展 ====
    virtual HcclResult setDevice(int ordinal) = 0;  // 设备绑定
};

class DefaultHcclApi : public HcclApi {
public:
    // 错误处理实现
    const char* getErrorString(HcclResult result) override {
        return HcclGetErrorString(result);
    }

    // 通信初始化实现
    HcclResult commInitRank(
        HcclComm* comm,
        int nranks,
        HcclUniqueId commId,
        int rank,
        HcclConfig* config) override {
        return HcclCommInitRank(comm, nranks, &commId, rank, config);
    }

    // AllReduce实现
    HcclResult allReduce(...) override {
        return HcclAllReduce(sendbuff, recvbuff, count, 
                           datatype, op, comm, stream);
    }
};


} // namespace comms
} // namespace torch
