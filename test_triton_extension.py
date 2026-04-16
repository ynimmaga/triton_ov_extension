import numpy as np
import openvino.runtime as ov

core = ov.Core()

# Load your extension
core.add_extension("./build/libtriton_ov_extension.so")
print("Extension loaded successfully")

# Load IR
model = core.read_model("./build/triton_add_model.xml")
compiled_model = core.compile_model(model, "CPU")

# Prepare inputs
input_a = np.array([1, 2, 3, 4], dtype=np.float32)
input_b = np.array([10, 20, 30, 40], dtype=np.float32)

# Run inference
result = compiled_model([input_a, input_b])
print("Output:", result[0])
