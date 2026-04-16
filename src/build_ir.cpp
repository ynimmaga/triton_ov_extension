#include <openvino/openvino.hpp>
#include "triton_add_op.hpp"
#include <iostream>

int main() {
    using namespace ov;

    // Create inputs
    auto a = std::make_shared<op::v0::Parameter>(element::f32, Shape{4});
    auto b = std::make_shared<op::v0::Parameter>(element::f32, Shape{4});

    // TritonAdd node
    auto add = std::make_shared<op::triton::TritonAdd>(a, b);

    // Build model
    auto model = std::make_shared<Model>(OutputVector{add}, ParameterVector{a, b}, "triton_add_model");

    // Validate and infer types
    model->validate_nodes_and_infer_types();

    // Export IR
    std::string xml_path = "triton_add_model.xml";
    std::string bin_path = "triton_add_model.bin";

    serialize(model, xml_path, bin_path);

    std::cout << "IR model generated: " << xml_path << " + " << bin_path << std::endl;

    return 0;
}
