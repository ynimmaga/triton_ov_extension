#include <openvino/runtime/core.hpp>
#include "triton_add_op.hpp"

OPENVINO_CREATE_EXTENSIONS(
    std::vector<ov::Extension::Ptr>{
        std::make_shared<ov::OpExtension<ov::op::triton::TritonAdd>>()
    });
