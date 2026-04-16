#include "triton_add_op.hpp"

namespace ov {
namespace op {
namespace triton {

// Constructor with inputs
TritonAdd::TritonAdd(const ov::Output<ov::Node>& a,
                     const ov::Output<ov::Node>& b) {
    set_arguments({a, b});
    constructor_validate_and_infer_types();
}

// Shape and type inference
void TritonAdd::validate_and_infer_types() {
    const auto& input0_shape = get_input_partial_shape(0);
    const auto& input1_shape = get_input_partial_shape(1);

    NODE_VALIDATION_CHECK(
        this,
        input0_shape.compatible(input1_shape),
        "TritonAdd inputs must have compatible shapes"
    );

    set_output_type(
        0,
        get_input_element_type(0),
        input0_shape
    );
}

// Clone method required by OpenVINO graph transformations
std::shared_ptr<ov::Node> TritonAdd::clone_with_new_inputs(
        const ov::OutputVector& new_args) const {

    check_new_args_count(this, new_args);

    return std::make_shared<TritonAdd>(
        new_args.at(0),
        new_args.at(1)
    );
}

}  // namespace triton
}  // namespace op
}  // namespace ov
