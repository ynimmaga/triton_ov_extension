#pragma once

#include <openvino/op/op.hpp>

namespace ov {
namespace op {
namespace triton {

class TritonAdd : public ov::op::Op {
public:
    OPENVINO_OP("TritonAdd", "triton_ops");

    // Default constructor for serialization
    TritonAdd() = default;

    // Main constructor
    TritonAdd(const ov::Output<ov::Node>& a,
              const ov::Output<ov::Node>& b);

    // Shape/type inference
    void validate_and_infer_types() override;

    // Required for graph rewrites / cloning
    std::shared_ptr<ov::Node> clone_with_new_inputs(
        const ov::OutputVector& new_args) const override;

    bool evaluate(ov::TensorVector& outputs,
              const ov::TensorVector& inputs) const override;

    bool has_evaluate() const override;

};

}  // namespace triton
}  // namespace op
}  // namespace ov
