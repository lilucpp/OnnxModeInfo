#include "ModelViewer.h"
#include <locale>
#include <codecvt>

ModelViewer::ModelViewer(const std::string& model_path) 
    : model_path_(model_path), 
      env_(ORT_LOGGING_LEVEL_WARNING, "ONNXModelViewer"),
      session_(nullptr) {
    // Convert string to wide string for Windows
    std::wstring widestr = std::wstring(model_path_.begin(), model_path_.end());
    session_ = Ort::Session(env_, widestr.c_str(), Ort::SessionOptions{nullptr});
}

void ModelViewer::PrintModelInfo() {
    std::cout << "==================== Model Information ====================" << std::endl;
    
    size_t num_inputs = session_.GetInputCount();
    size_t num_outputs = session_.GetOutputCount();
    
    std::cout << "Number of Inputs: " << num_inputs << std::endl;
    std::cout << "Number of Outputs: " << num_outputs << std::endl;
    
    PrintInputsInfo();
    PrintOutputsInfo();
}

void ModelViewer::PrintInputsInfo() {
    std::cout << "\n==================== Input Information ====================" << std::endl;
    
    Ort::AllocatorWithDefaultOptions allocator;
    size_t num_inputs = session_.GetInputCount();
    
    for (size_t i = 0; i < num_inputs; i++) {
        // Get input name
        auto input_name = session_.GetInputNameAllocated(i, allocator);
        std::cout << "Input #" << i << ": " << input_name.get() << std::endl;

        // Get input type information
        auto input_type_info = session_.GetInputTypeInfo(i);
        PrintTensorInfo(input_name.get(), input_type_info);
    }
}

void ModelViewer::PrintOutputsInfo() {
    std::cout << "\n==================== Output Information ====================" << std::endl;
    
    Ort::AllocatorWithDefaultOptions allocator;
    size_t num_outputs = session_.GetOutputCount();
    
    for (size_t i = 0; i < num_outputs; i++) {
        // Get output name
        auto output_name = session_.GetOutputNameAllocated(i, allocator);
        std::cout << "Output #" << i << ": " << output_name.get() << std::endl;

        // Get output type information
        auto output_type_info = session_.GetOutputTypeInfo(i);
        PrintTensorInfo(output_name.get(), output_type_info);
    }
}

void ModelViewer::PrintNodesInfo() {
    std::cout << "\n==================== Node Information ====================" << std::endl;
    std::cout << "Note: Current version does not fully support node information viewing" << std::endl;
    // In the current ONNX Runtime C++ API, getting detailed node information is difficult
    // Need more advanced implementation methods
}

void ModelViewer::PrintMetadata() {
    std::cout << "\n==================== Model Metadata ====================" << std::endl;
    
    Ort::AllocatorWithDefaultOptions allocator;
    
    // Try to get model metadata
    try {
        auto metadata = session_.GetModelMetadata();
        
        // Get producer name
        auto producer_name = metadata.GetProducerNameAllocated(allocator);
        std::cout << "Producer Name: " << producer_name.get() << std::endl;
        
        // Get graph name
        auto graph_name = metadata.GetGraphNameAllocated(allocator);
        std::cout << "Graph Name: " << graph_name.get() << std::endl;
        
        // Get domain
        auto domain = metadata.GetDomainAllocated(allocator);
        std::cout << "Domain: " << domain.get() << std::endl;
        
        // Get description
        auto description = metadata.GetDescriptionAllocated(allocator);
        std::cout << "Description: " << description.get() << std::endl;
        
        // Get graph description
        auto graph_description = metadata.GetGraphDescriptionAllocated(allocator);
        std::cout << "Graph Description: " << graph_description.get() << std::endl;
        
        // Get version
        auto version = metadata.GetVersion();
        std::cout << "Version: " << version << std::endl;
        
        // Get custom metadata map keys
        auto custom_metadata_keys = metadata.GetCustomMetadataMapKeysAllocated(allocator);
        if (!custom_metadata_keys.empty()) {
            std::cout << "Custom Metadata Keys:" << std::endl;
            for (const auto& key : custom_metadata_keys) {
                std::cout << "  " << key.get() << std::endl;
                
                // Try to get the value for each key
                auto value = metadata.LookupCustomMetadataMapAllocated(key.get(), allocator);
                if (value) {
                    std::cout << "    Value: " << value.get() << std::endl;
                } else {
                    std::cout << "    Value: (null)" << std::endl;
                }
            }
        } else {
            std::cout << "No custom metadata found." << std::endl;
        }
    } catch (const Ort::Exception& ex) {
        std::cout << "Metadata not available or error occurred: " << ex.what() << std::endl;
    }
}

void ModelViewer::PrintTensorInfo(const std::string& name, const Ort::TypeInfo& type_info) {
    auto tensor_info = type_info.GetTensorTypeAndShapeInfo();
    auto shape = tensor_info.GetShape();
    auto type = tensor_info.GetElementType();
    
    std::cout << "  Type: " << GetTensorElementTypeString(type) << std::endl;
    
    std::cout << "  Shape: [";
    for (size_t j = 0; j < shape.size(); j++) {
        if (j > 0) std::cout << ", ";
        if (shape[j] < 0) {
            std::cout << "?";  // Dynamic dimension
        } else {
            std::cout << shape[j];
        }
    }
    std::cout << "]" << std::endl;
}

std::string ModelViewer::GetTensorElementTypeString(ONNXTensorElementDataType type) {
    switch (type) {
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT: return "FLOAT";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_UINT8: return "UINT8";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_INT8: return "INT8";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_UINT16: return "UINT16";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_INT16: return "INT16";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_INT32: return "INT32";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_INT64: return "INT64";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_STRING: return "STRING";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_BOOL: return "BOOL";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16: return "FLOAT16";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_DOUBLE: return "DOUBLE";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_UINT32: return "UINT32";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_UINT64: return "UINT64";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_COMPLEX64: return "COMPLEX64";
        case ONNX_TENSOR_ELEMENT_DATA_TYPE_COMPLEX128: return "COMPLEX128";
        default: return "UNKNOWN";
    }
}