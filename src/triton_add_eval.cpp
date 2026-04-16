#include "../include/triton_add_op.hpp"
#include <openvino/runtime/tensor.hpp>
#include <dlfcn.h>
#include <stdexcept>

namespace {

using kernel_fn_t = void(*)(float*, float*, float*, size_t);

kernel_fn_t load_triton_kernel() {
    static void* handle =
        dlopen("/home/icx-6338/.triton/cache/EQ32NWLBOJ5OGVM2BO4TYOKAJPUS5O7SQYHV4UQKV66LOVCQDQ5A/add_kernel.so",
               RTLD_NOW);

    if (!handle)
        throw std::runtime_error(dlerror());

    auto fn = (kernel_fn_t)dlsym(handle, "add_kernel");
    if (!fn)
        throw std::runtime_error(dlerror());

    return fn;
}

} // namespace

namespace ov {
namespace op {
namespace triton {

bool TritonAdd::evaluate(ov::TensorVector& outputs,
                         const ov::TensorVector& inputs) const {

    auto fn = load_triton_kernel();

    float* a = inputs[0].data<float>();
    float* b = inputs[1].data<float>();
    float* out = outputs[0].data<float>();

    size_t N = inputs[0].get_size();

    fn(a, b, out, N);

    return true;
}

bool TritonAdd::has_evaluate() const {
    return true;
}

} // namespace triton
} // namespace op
} // namespace ov

/*

#include "../include/triton_add_op.hpp"
#include <openvino/runtime/tensor.hpp>
#include <dlfcn.h>

namespace {

using kernel_fn_t = void(*)(float*, float*, float*, size_t);

kernel_fn_t load_triton_kernel() {
    static void* handle =
        dlopen("/home/icx-6338/.triton/cache/EQ32NWLBOJ5OGVM2BO4TYOKAJPUS5O7SQYHV4UQKV66LOVCQDQ5A/add_kernel.so",
               RTLD_NOW);

    if (!handle)
        throw std::runtime_error(dlerror());

    auto fn = (kernel_fn_t)dlsym(handle, "add_kernel");
    if (!fn)
        throw std::runtime_error(dlerror());

    return fn;
}

}  // namespace

bool evaluate(const std::shared_ptr<ov::op::triton::TritonAdd>& op,
              ov::TensorVector& outputs,
              const ov::TensorVector& inputs) {

    auto fn = load_triton_kernel();

    float* a = inputs[0].data<float>();
    float* b = inputs[1].data<float>();
    float* out = outputs[0].data<float>();

    size_t N = inputs[0].get_size();

    fn(a, b, out, N);

    return true;
}

*/
