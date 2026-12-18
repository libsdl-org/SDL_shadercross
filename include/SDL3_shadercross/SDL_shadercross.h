/*
  Simple DirectMedia Layer Shader Cross Compiler
  Copyright (C) 2024 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

/* WIKI CATEGORY: SDLShaderCross */

/**
 * # CategorySDLShaderCross
 *
 * SDL_shadercross is a library that translates shaders between formats, for
 * use with SDL3's GPU API.
 *
 * It also offers a command line tool for offline translation, but this API is
 * for apps that want to translate shaders at runtime.
 */

#ifndef SDL_SHADERCROSS_H
#define SDL_SHADERCROSS_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_begin_code.h>
#include <SDL3/SDL_gpu.h>

/* Set up for C function definitions, even when using C++ */
#ifdef __cplusplus
extern "C" {
#endif

/**
 * The current major version of the SDL_shadercross headers.
 *
 * If this were SDL_shadercross version 3.2.1, this value would be 3.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 */
#define SDL_SHADERCROSS_MAJOR_VERSION   3

/**
 * The current minor version of the SDL_shadercross headers.
 *
 * If this were SDL_shadercross version 3.2.1, this value would be 2.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 */
#define SDL_SHADERCROSS_MINOR_VERSION   0

/**
 * The current micro (or patchlevel) version of the SDL_shadercross headers.
 *
 * If this were SDL_shadercross version 3.2.1, this value would be 1.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 */
#define SDL_SHADERCROSS_MICRO_VERSION   0


/**
 * A enum of datatypes for variable metadata.
 *
 * \since This enum is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_IOVarMetadata
 */
typedef enum SDL_ShaderCross_IOVarType {
    SDL_SHADERCROSS_IOVAR_TYPE_UNKNOWN,  /**< Unknown data type. */
    SDL_SHADERCROSS_IOVAR_TYPE_INT8,     /**< Signed 8-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_UINT8,    /**< Unsigned 8-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_INT16,    /**< Signed 16-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_UINT16,   /**< Unsigned 16-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_INT32,    /**< Signed 32-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_UINT32,   /**< Unsigned 32-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_INT64,    /**< Signed 64-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_UINT64,   /**< Unsigned 64-bit integer. */
    SDL_SHADERCROSS_IOVAR_TYPE_FLOAT16,  /**< Signed 16-bit floating point. */
    SDL_SHADERCROSS_IOVAR_TYPE_FLOAT32,  /**< Signed 32-bit floating point. */
    SDL_SHADERCROSS_IOVAR_TYPE_FLOAT64   /**< Signed 64-bit floating point. */
} SDL_ShaderCross_IOVarType;

/**
 * A enum of the shader stage.
 *
 * \since This enum is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_SPIRV_Info
 * \sa SDL_ShaderCross_HLSL_Info
 */
typedef enum SDL_ShaderCross_ShaderStage
{
   SDL_SHADERCROSS_SHADERSTAGE_VERTEX,
   SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT,
   SDL_SHADERCROSS_SHADERSTAGE_COMPUTE
} SDL_ShaderCross_ShaderStage;

/**
 * Metadata about a variable in a shader.
 *
 * This generally covers inputs and outputs, not local vars in a function.
 *
 * \since This struct is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_GraphicsShaderMetadata
 */
typedef struct SDL_ShaderCross_IOVarMetadata
{
    char *name;                             /**< The UTF-8 name of the variable. */
    Uint32 location;                        /**< The location of the variable. */
    SDL_ShaderCross_IOVarType vector_type;  /**< The vector type of the variable. */
    Uint32 vector_size;                     /**< The number of components in the vector type of the variable. */
} SDL_ShaderCross_IOVarMetadata;

/**
 * Info on what resources a given shader references.
 *
 * \since This struct is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_GraphicsShaderMetadata
 * \sa SDL_ShaderCross_CompileGraphicsShaderFromSPIRV
 */
typedef struct SDL_ShaderCross_GraphicsShaderResourceInfo
{
    Uint32 num_samplers;                     /**< The number of samplers defined in the shader. */
    Uint32 num_storage_textures;             /**< The number of storage textures defined in the shader. */
    Uint32 num_storage_buffers;              /**< The number of storage buffers defined in the shader. */
    Uint32 num_uniform_buffers;              /**< The number of uniform buffers defined in the shader. */
} SDL_ShaderCross_GraphicsShaderResourceInfo;

/**
 * Provides a graphic's shader's metadata.
 *
 * This information is obtained through reflection APIs. This is for graphics
 * shaders. Compute pipelines use SDL_ShaderCross_ComputePipelineMetadata
 * instead.
 *
 * \sa SDL_ShaderCross_ReflectGraphicsSPIRV
 * \sa SDL_ShaderCross_ComputePipelineMetadata
 */
typedef struct SDL_ShaderCross_GraphicsShaderMetadata
{
    SDL_ShaderCross_GraphicsShaderResourceInfo resource_info; /**< Sub-struct containing the resource info of the shader. */
    Uint32 num_inputs;                       /**< The number of inputs defined in the shader. */
    SDL_ShaderCross_IOVarMetadata *inputs;   /**< The inputs defined in the shader. */
    Uint32 num_outputs;                      /**< The number of outputs defined in the shader. */
    SDL_ShaderCross_IOVarMetadata *outputs;  /**< The outputs defined in the shader. */
} SDL_ShaderCross_GraphicsShaderMetadata;

/**
 * Provides a compute pipeline's metadata.
 *
 * This information is obtained through reflection APIs. This is for compute
 * pipelines. Graphics shaders use SDL_ShaderCross_GraphicsShaderMetadata
 * instead.
 *
 * \sa SDL_ShaderCross_ReflectComputeSPIRV
 * \sa SDL_ShaderCross_CompileComputePipelineFromSPIRV
 * \sa SDL_ShaderCross_GraphicsShaderMetadata
 */
typedef struct SDL_ShaderCross_ComputePipelineMetadata
{
    Uint32 num_samplers;                    /**< The number of samplers defined in the shader. */
    Uint32 num_readonly_storage_textures;   /**< The number of readonly storage textures defined in the shader. */
    Uint32 num_readonly_storage_buffers;    /**< The number of readonly storage buffers defined in the shader. */
    Uint32 num_readwrite_storage_textures;  /**< The number of read-write storage textures defined in the shader. */
    Uint32 num_readwrite_storage_buffers;   /**< The number of read-write storage buffers defined in the shader. */
    Uint32 num_uniform_buffers;             /**< The number of uniform buffers defined in the shader. */
    Uint32 threadcount_x;                   /**< The number of threads in the X dimension. */
    Uint32 threadcount_y;                   /**< The number of threads in the Y dimension. */
    Uint32 threadcount_z;                   /**< The number of threads in the Z dimension. */
} SDL_ShaderCross_ComputePipelineMetadata;

/**
 * Various parameters that can be specified when transpiling from SPIR-V.
 *
 * \since This struct is available since SDL_shadercross 3.0.0.
 */
typedef struct SDL_ShaderCross_SPIRV_Info
{
    const Uint8 *bytecode;                     /**< The SPIRV bytecode. */
    size_t bytecode_size;                      /**< The length of the SPIRV bytecode. */
    const char *entrypoint;                    /**< The entry point function name for the shader in UTF-8. */
    SDL_ShaderCross_ShaderStage shader_stage;  /**< The shader stage to transpile the shader with. */
    SDL_PropertiesID props;                    /**< A properties ID for extensions. Should be 0 if no extensions are needed. */
} SDL_ShaderCross_SPIRV_Info;

/**
 * A boolean property used when compiling HLSL code to provide debug info.
 *
 * When true, allows debug info to be emitted when relevant. Should only be
 * used with debugging tools like Renderdoc. Defaults to false.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 * \sa SDL_ShaderCross_CompileSPIRVFromHLSL
 */
#define SDL_SHADERCROSS_PROP_SHADER_DEBUG_ENABLE_BOOLEAN "SDL_shadercross.spirv.debug.enable"

/**
 * A string property used when compiling HLSL code to provide a debug name.
 *
 * When set, this provides a UTF-8 name to be used with the shader. This
 * string can be used with debugging tools like Renderdoc to identify a
 * shader.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 * \sa SDL_ShaderCross_CompileSPIRVFromHLSL
 */
#define SDL_SHADERCROSS_PROP_SHADER_DEBUG_NAME_STRING "SDL_shadercross.spirv.debug.name"

/**
 * A boolean property used when compiling HLSL code to cull unused bindings.
 *
 * When true, indicates that the compiler should cull unused shader resources.
 * This behavior is disabled by default.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 * \sa SDL_ShaderCross_CompileSPIRVFromHLSL
 */
#define SDL_SHADERCROSS_PROP_SHADER_CULL_UNUSED_BINDINGS_BOOLEAN "SDL_shadercross.spirv.cull_unused_bindings"

/**
 * A boolean property to avoid a roundtrip when targeting D3D12 bytecode.
 *
 * When true, the SPIRV roundtrip is skipped. Do not use this property if your
 * shader uses Structured Buffers. This behavior is disabled by default.
 *
 * \since This macro is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 */
#define SDL_SHADERCROSS_PROP_HLSL_SKIP_SPIRV_ROUNDTRIP_BOOLEAN "SDL_shadercross.hlsl.skip_spirv_roundtrip"

/**
 * Used to specify HLSL preprocess definitions for compiles.
 *
 * These are simple name/value pairs, as if the shader started with:
 *
 * ```c
 * #define name value
 * ```
 *
 * Specifying a NULL value defines a symbol with an empty value, like:
 *
 * ```c
 * #define name
 * ```
 *
 * So that `#ifdef name` would be true.
 *
 * \since This struct is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_HLSL_Info
 */
typedef struct SDL_ShaderCross_HLSL_Define
{
    char *name;   /**< The define name. */
    char *value;  /**< An optional value for the define. Can be NULL. */
} SDL_ShaderCross_HLSL_Define;

/**
 * Information needed to compile an HLSL shader.
 *
 * \since This struct is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 * \sa SDL_ShaderCross_CompileSPIRVFromHLSL
 */
typedef struct SDL_ShaderCross_HLSL_Info
{
    const char *source;                        /**< The HLSL source code for the shader. */
    const char *entrypoint;                    /**< The entry point function name for the shader in UTF-8. */
    const char *include_dir;                   /**< The include directory for shader code. Optional, can be NULL. */
    SDL_ShaderCross_HLSL_Define *defines;      /**< An array of defines. Optional, can be NULL. If not NULL, must be terminated with a fully NULL define struct. */
    SDL_ShaderCross_ShaderStage shader_stage;  /**< The shader stage to compile the shader with. */
    SDL_PropertiesID props;                    /**< A properties ID for extensions. Should be 0 if no extensions are needed. */
} SDL_ShaderCross_HLSL_Info;

typedef struct SDL_ShaderCross_WGSL_Settings {
    /**
     * Allow non-uniform derivatives.
     * This is required for shaders that conditionally access GPU memory.
     * (e.g, a shader which only samples a texture if X condition is met)
     *
     * NOTE: Not entirely sure this explanation is correct? I'm stupid.
     */
    bool allowNonUniformDerivatives;
    /**
     * Ignore unreachable code warnings.
     */
    bool ignoreUnreachableCodeWarnings;
    /**
     * Minify the WGSL output.
     * This will make the final WGSL output practically unreadable.
     */
    bool minifyOutput;
} SDL_ShaderCross_WGSL_Settings;

/**
 * Initializes SDL_shadercross.
 *
 * This must be called before using any other SDL_shadercross functions.
 *
 * \returns true on success, false otherwise.
 *
 * \threadsafety This should only be called once, from a single thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_Quit
 */
extern SDL_DECLSPEC bool SDLCALL SDL_ShaderCross_Init(void);

/**
 * Deinitializes SDL_shadercross.
 *
 * This must be called last, when the app is done using SDL_shadercross.
 *
 * \threadsafety This should only be called once, from a single thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_Init
 */
extern SDL_DECLSPEC void SDLCALL SDL_ShaderCross_Quit(void);

/**
 * Get the supported shader formats that SPIRV cross-compilation can output.
 *
 * \returns GPU shader formats supported by SPIRV cross-compilation.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_GPUShaderFormat SDLCALL SDL_ShaderCross_GetSPIRVShaderFormats(void);

/**
 * Transpile to MSL code from SPIRV code.
 *
 * You must SDL_free the returned string once you are done with it.
 *
 * These are the optional properties that can be used:
 *
 * - `SDL_SHADERCROSS_PROP_SPIRV_MSL_VERSION_STRING`: specifies the MSL
 *   version that should be emitted. Defaults to 1.2.0.
 *
 * \param info a struct describing the shader to transpile.
 * \returns an SDL_malloc'd string containing MSL code.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_TranspileMSLFromSPIRV(
    const SDL_ShaderCross_SPIRV_Info *info);

#define SDL_SHADERCROSS_PROP_SPIRV_MSL_VERSION_STRING "SDL_shadercross.spirv.msl.version"


/**
 * Transpile to HLSL code from SPIRV code.
 *
 * You must SDL_free the returned string once you are done with it.
 *
 * These are the optional properties that can be used:
 *
 * - `SDL_SHADERCROSS_PROP_SPIRV_PSSL_COMPATIBILITY_BOOLEAN`: generates
 *   PSSL-compatible shader.
 *
 * \param info a struct describing the shader to transpile.
 * \returns an SDL_malloc'd string containing HLSL code.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_TranspileHLSLFromSPIRV(
    const SDL_ShaderCross_SPIRV_Info *info);

#define SDL_SHADERCROSS_PROP_SPIRV_PSSL_COMPATIBILITY_BOOLEAN "SDL_shadercross.spirv.pssl.compatibility"


/**
 * Transpile to WGSL code from SPIRV code.
 *
 * You must SDL_free the returned string once you are done with it.
 *
 * \param info a struct describing the shader to transpile.
 * \param settings a struct defining WGSL output settings. Can be NULL.
 * \returns an SDL_malloc'd string containing WGSL code.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_TranspileWGSLFromSPIRV(
    const SDL_ShaderCross_SPIRV_Info *info, const SDL_ShaderCross_WGSL_Settings *settings);

/**
 * Compile DXBC bytecode from SPIRV code.
 *
 * You must SDL_free the returned buffer once you are done with it.
 *
 * \param info a struct describing the shader to transpile.
 * \param size filled in with the bytecode buffer size.
 * \returns an SDL_malloc'd buffer containing DXBC bytecode.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_CompileDXBCFromSPIRV(
    const SDL_ShaderCross_SPIRV_Info *info,
    size_t *size);

/**
 * Compile DXIL bytecode from SPIRV code.
 *
 * You must SDL_free the returned buffer once you are done with it.
 *
 * \param info a struct describing the shader to transpile.
 * \param size filled in with the bytecode buffer size.
 * \returns an SDL_malloc'd buffer containing DXIL bytecode.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_CompileDXILFromSPIRV(
    const SDL_ShaderCross_SPIRV_Info *info,
    size_t *size);

/**
 * Compile an SDL GPU shader from SPIRV code.
 *
 * If your shader source is HLSL, you should obtain SPIR-V bytecode from
 * SDL_ShaderCross_CompileSPIRVFromHLSL().
 *
 * \param device the SDL GPU device.
 * \param info a struct describing the shader to transpile.
 * \param resource_info a struct describing resource info of the shader. Can
 *                      be obtained from
 *                      SDL_ShaderCross_ReflectGraphicsSPIRV().
 * \param props a properties object filled in with extra shader metadata.
 * \returns a compiled SDL_GPUShader.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_GPUShader * SDLCALL SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(
    SDL_GPUDevice *device,
    const SDL_ShaderCross_SPIRV_Info *info,
    const SDL_ShaderCross_GraphicsShaderResourceInfo *resource_info,
    SDL_PropertiesID props);

/**
 * Compile an SDL GPU compute pipeline from SPIRV code.
 *
 * If your shader source is HLSL, you should obtain SPIR-V bytecode from
 * SDL_ShaderCross_CompileSPIRVFromHLSL().
 *
 * \param device the SDL GPU device.
 * \param info a struct describing the shader to transpile.
 * \param metadata a struct describing shader metadata. Can be obtained from
 *                 SDL_ShaderCross_ReflectComputeSPIRV().
 * \param props a properties object filled in with extra shader metadata.
 * \returns a compiled SDL_GPUComputePipeline.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_GPUComputePipeline * SDLCALL SDL_ShaderCross_CompileComputePipelineFromSPIRV(
    SDL_GPUDevice *device,
    const SDL_ShaderCross_SPIRV_Info *info,
    const SDL_ShaderCross_ComputePipelineMetadata *metadata,
    SDL_PropertiesID props);

/**
 * Reflect graphics shader info from SPIRV code.
 *
 * If your shader source is HLSL, you should obtain SPIR-V bytecode from
 * SDL_ShaderCross_CompileSPIRVFromHLSL().
 *
 * You must SDL_free the returned pointer when you are done with it.
 *
 * \param bytecode the SPIRV bytecode.
 * \param bytecode_size the length of the SPIRV bytecode.
 * \param props a properties object filled in with extra shader metadata,
 *              provided by the user.
 * \returns a metadata struct on success, NULL otherwise.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_ShaderCross_GraphicsShaderMetadata * SDLCALL SDL_ShaderCross_ReflectGraphicsSPIRV(
    const Uint8 *bytecode,
    size_t bytecode_size,
    SDL_PropertiesID props);

/**
 * Reflect compute pipeline info from SPIRV code.
 *
 * If your shader source is HLSL, you should obtain SPIR-V bytecode from
 * SDL_ShaderCross_CompileSPIRVFromHLSL().
 *
 * You must SDL_free the returned pointer when you are done with it.
 *
 * \param bytecode the SPIRV bytecode.
 * \param bytecode_size the length of the SPIRV bytecode.
 * \param props a properties object filled in with extra shader metadata,
 *              provided by the user.
 * \returns a metadata struct on success, NULL otherwise.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_ShaderCross_ComputePipelineMetadata * SDLCALL SDL_ShaderCross_ReflectComputeSPIRV(
    const Uint8 *bytecode,
    size_t bytecode_size,
    SDL_PropertiesID props);

/**
 * Get the supported shader formats that HLSL cross-compilation can output
 *
 * \returns GPU shader formats supported by HLSL cross-compilation.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC SDL_GPUShaderFormat SDLCALL SDL_ShaderCross_GetHLSLShaderFormats(void);

/**
 * Compile to DXBC bytecode from HLSL code via a SPIRV-Cross round trip.
 *
 * You must SDL_free the returned buffer once you are done with it.
 *
 * These are the optional properties that can be used:
 *
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_ENABLE_BOOLEAN`: allows debug info to
 *   be emitted when relevant. Should only be used with debugging tools like
 *   Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_NAME_STRING`: a UTF-8 name to be used
 *   with the shader. Relevant for use with debugging tools like Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_CULL_UNUSED_BINDINGS_BOOLEAN`: When true,
 *   indicates that the compiler should cull unused shader resources. This
 *   behavior is disabled by default.
 * - `SDL_SHADERCROSS_PROP_HLSL_SKIP_SPIRV_ROUNDTRIP_BOOLEAN`: When true, the
 *   SPIRV roundtrip is skipped. This behavior is disabled by default. Do not
 *   use this property if your shader uses Structured Buffers.
 *
 * \param info a struct describing the shader to transpile.
 * \param size filled in with the bytecode buffer size.
 * \returns an SDL_malloc'd buffer containing DXBC bytecode.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_CompileDXBCFromHLSL(
    const SDL_ShaderCross_HLSL_Info *info,
    size_t *size);

/**
 * Compile to DXIL bytecode from HLSL code via a SPIRV-Cross round trip.
 *
 * You must SDL_free the returned buffer once you are done with it.
 *
 * These are the optional properties that can be used:
 *
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_ENABLE_BOOLEAN`: allows debug info to
 *   be emitted when relevant. Should only be used with debugging tools like
 *   Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_NAME_STRING`: a UTF-8 name to be used
 *   with the shader. Relevant for use with debugging tools like Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_CULL_UNUSED_BINDINGS_BOOLEAN`: when true,
 *   indicates that the compiler should cull unused shader resources. This
 *   behavior is disabled by default.
 * - `SDL_SHADERCROSS_PROP_HLSL_SKIP_SPIRV_ROUNDTRIP_BOOLEAN`: when true, the
 *   SPIRV roundtrip is skipped. This behavior is disabled by default. Do not
 *   use this property if your shader uses Structured Buffers.
 *
 * \param info a struct describing the shader to transpile.
 * \param size filled in with the bytecode buffer size.
 * \returns an SDL_malloc'd buffer containing DXIL bytecode.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_CompileDXILFromHLSL(
    const SDL_ShaderCross_HLSL_Info *info,
    size_t *size);

/**
 * Compile to SPIRV bytecode from HLSL code.
 *
 * You must SDL_free the returned buffer once you are done with it.
 *
 * These are the optional properties that can be used:
 *
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_ENABLE_BOOLEAN`: allows debug info to
 *   be emitted when relevant. Should only be used with debugging tools like
 *   Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_DEBUG_NAME_STRING`: a UTF-8 name to be used
 *   with the shader. Relevant for use with debugging tools like Renderdoc.
 * - `SDL_SHADERCROSS_PROP_SHADER_CULL_UNUSED_BINDINGS_BOOLEAN`: when true,
 *   indicates that the compiler should cull unused shader resources. This
 *   behavior is disabled by default.
 *
 * \param info a struct describing the shader to transpile.
 * \param size filled in with the bytecode buffer size.
 * \returns an SDL_malloc'd buffer containing SPIRV bytecode.
 *
 * \threadsafety It is safe to call this function from any thread.
 *
 * \since This function is available since SDL_shadercross 3.0.0.
 *
 * \sa SDL_ShaderCross_CompileDXBCFromHLSL
 * \sa SDL_ShaderCross_CompileDXILFromHLSL
 */
extern SDL_DECLSPEC void * SDLCALL SDL_ShaderCross_CompileSPIRVFromHLSL(
    const SDL_ShaderCross_HLSL_Info *info,
    size_t *size);

#ifdef __cplusplus
}
#endif
#include <SDL3/SDL_close_code.h>

#endif /* SDL_SHADERCROSS_H */
