/*
 * Stub implementations for functions from excluded Mesa/RADV files.
 * These are needed because radv_shader.c and ac_cmdbuf.c reference
 * functions from video, ray tracing, and Vulkan runtime files that
 * are too complex to build standalone.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "nir.h"
#include "util/macros.h"

/* === From ac_gpu_info.c (excluded — needs Linux DRM/addrlib) === */
#include "ac_gpu_info.h"
void ac_get_harvested_configs(const struct radeon_info *info, unsigned raster_config,
                              unsigned *raster_config_1, unsigned *raster_config_se)
{
   if (raster_config_1)
      *raster_config_1 = 0;
   if (raster_config_se)
      memset(raster_config_se, 0, sizeof(unsigned) * 4);
}

uint32_t ac_gfx103_get_cu_mask_ps(const struct radeon_info *info)
{
   return ~0u;
}

/* === From ac_vcn_dec.c (excluded — video decode) === */
#include "ac_vcn_dec.h"
struct ac_video_dec *ac_vcn_create_jpeg_decoder(const struct radeon_info *info,
                                                 struct ac_video_dec_session_param *param)
{
   return NULL;
}

struct ac_video_dec *ac_vcn_create_video_decoder(const struct radeon_info *info,
                                                  struct ac_video_dec_session_param *param)
{
   return NULL;
}

uint32_t ac_vcn_dec_dpb_alignment(const struct radeon_info *info,
                                   struct ac_video_dec_session_param *param)
{
   return 0;
}

uint32_t ac_vcn_dec_dpb_size(const struct radeon_info *info,
                              struct ac_video_dec_session_param *param)
{
   return 0;
}

void ac_vcn_dec_init_regs(struct ac_vcn_dec_reg *reg, enum vcn_version version)
{
   memset(reg, 0, sizeof(*reg));
}

/* === From vk_shader.c / vk_nir.c (excluded — needs full Vulkan runtime) === */
#include "vk_util.h"
struct nir_spirv_specialization *vk_spec_info_to_nir_spirv(const VkSpecializationInfo *vk_spec_info)
{
   return NULL;
}

#include "vk_nir.h"
uint32_t vk_spirv_version(const uint32_t *spirv_data, size_t spirv_size_B)
{
   if (spirv_size_B < 4)
      return 0;
   return spirv_data[1];
}

bool nir_vk_is_not_xfb_output(nir_variable *var, void *data)
{
   return true;
}

/* === From vk_debug_report.c (excluded) === */
#include "vk_debug_report.h"
void vk_debug_report(struct vk_debug_report *debug_report,
                     VkDebugReportFlagsEXT flags,
                     const struct vk_object_base *object,
                     size_t location,
                     int32_t messageCode,
                     const char *pLayerPrefix,
                     const char *pMessage)
{
   /* no-op */
}

/* === From radv_nir_rt_stage_functions.c (excluded — ray tracing) === */
nir_function_impl *radv_get_rt_shader_entrypoint(nir_shader *shader)
{
   return nir_shader_get_entrypoint(shader);
}

/* === From radv_nir_lower_ray_queries.c (excluded — ray tracing) === */
#include "radv_nir.h"
bool radv_nir_lower_ray_queries(nir_shader *shader, const struct radv_compiler_info *compiler_info)
{
   return false;
}

/* === From tools/radv_debug_nir.c (excluded — needs full driver) === */
#include "tools/radv_debug_nir.h"
void radv_build_printf_args(struct radv_debug_nir *debug_nir, nir_builder *b,
                            const char *format, uint32_t argc,
                            nir_def **args)
{
   /* no-op */
}

/* === From radv_sampler.c (excluded — needs full driver) === */
#include "radv_sampler.h"
void radv_make_sampler_descriptor(const struct radv_compiler_info *compiler_info,
                                  const struct vk_sampler_state *sampler_state,
                                  uint32_t *desc)
{
   memset(desc, 0, 16);
}

void vk_sampler_state_init(struct vk_sampler_state *state,
                           const VkSamplerCreateInfo *pCreateInfo)
{
   memset(state, 0, sizeof(*state));
}

/* === From vk_format.c (excluded — compilation errors) ===
 * The buffer and colour formats: libpsbc's vertex input layout
 * (PsbcVertexAttrib.format) goes through here, and radv looks up
 * attachment formats with it. Block-compressed, depth and YCbCr formats
 * stay PIPE_FORMAT_NONE. */
#include "vk_format.h"
enum pipe_format vk_format_to_pipe_format(VkFormat vkformat)
{
#define F(vk, pipe) case VK_FORMAT_##vk: return PIPE_FORMAT_##pipe;
#define N4(bits, vks, ps)                                            \
   F(R##bits##vks,                     R##bits##ps)                  \
   F(R##bits##G##bits##vks,            R##bits##G##bits##ps)         \
   F(R##bits##G##bits##B##bits##vks,   R##bits##G##bits##B##bits##ps) \
   F(R##bits##G##bits##B##bits##A##bits##vks, R##bits##G##bits##B##bits##A##bits##ps)
   switch (vkformat) {
   N4(8, _UNORM, _UNORM)   N4(8, _SNORM, _SNORM)
   N4(8, _USCALED, _USCALED) N4(8, _SSCALED, _SSCALED)
   N4(8, _UINT, _UINT)     N4(8, _SINT, _SINT)
   N4(8, _SRGB, _SRGB)
   N4(16, _UNORM, _UNORM)  N4(16, _SNORM, _SNORM)
   N4(16, _USCALED, _USCALED) N4(16, _SSCALED, _SSCALED)
   N4(16, _UINT, _UINT)    N4(16, _SINT, _SINT)
   N4(16, _SFLOAT, _FLOAT)
   N4(32, _UINT, _UINT)    N4(32, _SINT, _SINT)
   N4(32, _SFLOAT, _FLOAT)
   F(B8G8R8A8_UNORM, B8G8R8A8_UNORM)
   F(B8G8R8A8_SNORM, B8G8R8A8_SNORM)
   F(B8G8R8A8_UINT, B8G8R8A8_UINT)
   F(B8G8R8A8_SINT, B8G8R8A8_SINT)
   F(B8G8R8A8_SRGB, B8G8R8A8_SRGB)
   F(B8G8R8_UNORM, B8G8R8_UNORM)
   F(A8B8G8R8_UNORM_PACK32, R8G8B8A8_UNORM)
   F(A8B8G8R8_SNORM_PACK32, R8G8B8A8_SNORM)
   F(A8B8G8R8_UINT_PACK32, R8G8B8A8_UINT)
   F(A8B8G8R8_SINT_PACK32, R8G8B8A8_SINT)
   F(A8B8G8R8_SRGB_PACK32, R8G8B8A8_SRGB)
   F(A2B10G10R10_UNORM_PACK32, R10G10B10A2_UNORM)
   F(A2B10G10R10_SNORM_PACK32, R10G10B10A2_SNORM)
   F(A2B10G10R10_USCALED_PACK32, R10G10B10A2_USCALED)
   F(A2B10G10R10_SSCALED_PACK32, R10G10B10A2_SSCALED)
   F(A2B10G10R10_UINT_PACK32, R10G10B10A2_UINT)
   F(A2B10G10R10_SINT_PACK32, R10G10B10A2_SINT)
   F(A2R10G10B10_UNORM_PACK32, B10G10R10A2_UNORM)
   F(A2R10G10B10_SNORM_PACK32, B10G10R10A2_SNORM)
   F(A2R10G10B10_USCALED_PACK32, B10G10R10A2_USCALED)
   F(A2R10G10B10_SSCALED_PACK32, B10G10R10A2_SSCALED)
   F(A2R10G10B10_UINT_PACK32, B10G10R10A2_UINT)
   F(A2R10G10B10_SINT_PACK32, B10G10R10A2_SINT)
   F(B10G11R11_UFLOAT_PACK32, R11G11B10_FLOAT)
   F(E5B9G9R9_UFLOAT_PACK32, R9G9B9E5_FLOAT)
   F(R5G6B5_UNORM_PACK16, B5G6R5_UNORM)
   F(B5G6R5_UNORM_PACK16, R5G6B5_UNORM)
   F(A1R5G5B5_UNORM_PACK16, B5G5R5A1_UNORM)
   F(R4G4B4A4_UNORM_PACK16, A4B4G4R4_UNORM)
   F(B4G4R4A4_UNORM_PACK16, A4R4G4B4_UNORM)
   default: return PIPE_FORMAT_NONE;
   }
#undef N4
#undef F
}

const struct vk_format_ycbcr_info *vk_format_get_ycbcr_info(VkFormat format)
{
   return NULL;
}

/* === radv_parse_binary_debug_info — disabled by #if 0 in radv_shader.c === */
#include "radv_shader.h"
VkResult radv_parse_binary_debug_info(const struct radv_compiler_info *compiler_info,
                                      const struct radv_shader_binary *binary,
                                      struct radv_shader_debug_info *dbg)
{
   return VK_SUCCESS;
}
