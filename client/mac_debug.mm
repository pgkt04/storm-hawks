#include "debug_menu.hpp"
#include <imgui.h>
#import <AppKit/AppKit.h>
#import <CoreText/CoreText.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <bit>
#include <chrono>
#include <cstring>
#include <stdexcept>

namespace sky
{
  namespace
  {
    using Clock = std::chrono::steady_clock;

    struct MenuRenderer
    {
      id<MTLDevice> device;
      id<MTLRenderPipelineState> pipeline = nil;
      // The renderer allows at most two frames in flight on the same Metal queue.
      id<MTLBuffer> geometry[2]{};
      unsigned next = 0;
      Clock::time_point last{};
    };

    void add_font(ImFontAtlas& atlas)
    {
      ImFontConfig font;
      font.SizePixels = 18;
      auto face = CTFontCreateWithName(CFSTR("Helvetica"), font.SizePixels, nullptr);
      NSURL* url = CFBridgingRelease(CTFontCopyAttribute(face, kCTFontURLAttribute));
      CFRelease(face);
      NSData* bytes = url.isFileURL ? [NSData dataWithContentsOfURL:url options:NSDataReadingMappedIfSafe error:nullptr] : nil;
      if (bytes.length)
      {
        font.FontDataOwnedByAtlas = false;
        atlas.AddFontFromMemoryTTF(const_cast<void*>(bytes.bytes), static_cast<int>(bytes.length), font.SizePixels, &font);
      }
      else
        atlas.AddFontDefault(&font);
    }

    ImGuiKey key_for(unsigned code)
    {
      if (code >= 'A' && code <= 'Z')
        return static_cast<ImGuiKey>(ImGuiKey_A + code - 'A');
      if (code >= '0' && code <= '9')
        return static_cast<ImGuiKey>(ImGuiKey_0 + code - '0');
      if (code >= VK_F1 && code <= VK_F12)
        return static_cast<ImGuiKey>(ImGuiKey_F1 + code - VK_F1);
      switch (code)
      {
        case VK_TAB: return ImGuiKey_Tab;
        case VK_LEFT: return ImGuiKey_LeftArrow;
        case VK_RIGHT: return ImGuiKey_RightArrow;
        case VK_UP: return ImGuiKey_UpArrow;
        case VK_DOWN: return ImGuiKey_DownArrow;
        case VK_PRIOR: return ImGuiKey_PageUp;
        case VK_NEXT: return ImGuiKey_PageDown;
        case VK_HOME: return ImGuiKey_Home;
        case VK_END: return ImGuiKey_End;
        case VK_INSERT: return ImGuiKey_Insert;
        case VK_DELETE: return ImGuiKey_Delete;
        case VK_BACK: return ImGuiKey_Backspace;
        case VK_SPACE: return ImGuiKey_Space;
        case VK_RETURN: return ImGuiKey_Enter;
        case VK_ESCAPE: return ImGuiKey_Escape;
        case VK_CONTROL: return ImGuiMod_Ctrl;
        case VK_SHIFT: return ImGuiMod_Shift;
        case VK_MENU: return ImGuiMod_Alt;
        case VK_LWIN: return ImGuiMod_Super;
        default: return ImGuiKey_None;
      }
    }

    id<MTLRenderPipelineState> make_pipeline(id<MTLDevice> device)
    {
      static_assert(sizeof(ImDrawVert) == 20 && sizeof(ImDrawIdx) == 2);
      constexpr auto source = R"(
#include <metal_stdlib>
using namespace metal;

struct Vertex
{
  packed_float2 position, uv;
  uchar4 color;
};

struct Out
{
  float4 position [[position]];
  float2 uv;
  half4 color;
};

vertex Out menu_vertex(const device Vertex* vertices [[buffer(0)]], constant float2& size [[buffer(1)]], uint index [[vertex_id]])
{
  Vertex v = vertices[index];
  float2 p = float2(v.position) / size * float2(2, -2) + float2(-1, 1);
  return {float4(p, 0, 1), float2(v.uv), half4(v.color) / 255.0h};
}

fragment half4 menu_fragment(Out v [[stage_in]], texture2d<half> atlas [[texture(0)]])
{
  constexpr sampler linearSampler(filter::linear, address::clamp_to_edge);
  return v.color * atlas.sample(linearSampler, v.uv);
}
)";
      NSError* error = nil;
      auto library = [device newLibraryWithSource:[NSString stringWithUTF8String:source] options:nil error:&error];
      if (!library)
        throw std::runtime_error(error.localizedDescription.UTF8String);
      auto* descriptor = [MTLRenderPipelineDescriptor new];
      descriptor.vertexFunction = [library newFunctionWithName:@"menu_vertex"];
      descriptor.fragmentFunction = [library newFunctionWithName:@"menu_fragment"];
      auto* color = descriptor.colorAttachments[0];
      color.pixelFormat = MTLPixelFormatBGRA8Unorm;
      color.blendingEnabled = YES;
      color.sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
      color.sourceAlphaBlendFactor = MTLBlendFactorOne;
      color.destinationRGBBlendFactor = color.destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
      auto pipeline = [device newRenderPipelineStateWithDescriptor:descriptor error:&error];
      if (!pipeline)
        throw std::runtime_error(error.localizedDescription.UTF8String);
      return pipeline;
    }

    id<MTLTexture> texture_for(ImTextureID handle)
    {
      return (__bridge id<MTLTexture>)reinterpret_cast<void*>(handle);
    }

    void destroy_texture(ImTextureData& data)
    {
      if (data.GetTexID() != ImTextureID_Invalid)
      {
        CFRelease(reinterpret_cast<CFTypeRef>(data.GetTexID()));
        data.SetTexID(ImTextureID_Invalid);
      }
      data.SetStatus(ImTextureStatus_Destroyed);
    }

    void update_texture(id<MTLDevice> device, ImTextureData& data)
    {
      if (data.Status == ImTextureStatus_WantCreate)
      {
        auto* descriptor = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                              width:data.Width
                                                                             height:data.Height
                                                                          mipmapped:NO];
        descriptor.storageMode = MTLStorageModeShared;
        descriptor.usage = MTLTextureUsageShaderRead;
        auto texture = [device newTextureWithDescriptor:descriptor];
        if (!texture)
          throw std::runtime_error("Could not allocate the debug font atlas");
        [texture replaceRegion:MTLRegionMake2D(0, 0, data.Width, data.Height)
                   mipmapLevel:0 withBytes:data.GetPixels() bytesPerRow:data.GetPitch()];
        data.SetTexID(reinterpret_cast<ImTextureID>(CFBridgingRetain(texture)));
        data.SetStatus(ImTextureStatus_OK);
      }
      else if (data.Status == ImTextureStatus_WantUpdates)
      {
        auto texture = texture_for(data.GetTexID());
        for (const auto& r : data.Updates)
          [texture replaceRegion:MTLRegionMake2D(r.x, r.y, r.w, r.h)
                     mipmapLevel:0 withBytes:data.GetPixelsAt(r.x, r.y) bytesPerRow:data.GetPitch()];
        data.SetStatus(ImTextureStatus_OK);
      }
      else if (data.Status == ImTextureStatus_WantDestroy)
        destroy_texture(data);
    }
  }

  void DebugMenu::init(void* device)
  {
    setup();
    auto& io = ImGui::GetIO();
    io.BackendRendererUserData = new MenuRenderer{(__bridge id<MTLDevice>)device};
    io.BackendRendererName = "SkyRace Metal";
    io.BackendPlatformName = "SkyRace AppKit";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures | ImGuiBackendFlags_RendererHasVtxOffset;
    auto& platform = ImGui::GetPlatformIO();
    platform.Platform_GetClipboardTextFn = [](ImGuiContext*)
    {
      return [NSPasteboard.generalPasteboard stringForType:NSPasteboardTypeString].UTF8String;
    };
    platform.Platform_SetClipboardTextFn = [](ImGuiContext*, const char* text)
    {
      auto* clipboard = NSPasteboard.generalPasteboard;
      [clipboard clearContents];
      [clipboard setString:[NSString stringWithUTF8String:text] forType:NSPasteboardTypeString];
    };
  }

  DebugMenu::~DebugMenu()
  {
    if (current() != this)
      return;
    for (auto* texture : ImGui::GetPlatformIO().Textures)
      destroy_texture(*texture);
    auto& io = ImGui::GetIO();
    delete static_cast<MenuRenderer*>(io.BackendRendererUserData);
    io.BackendRendererUserData = nullptr;
    ImGui::DestroyContext();
  }

  bool DebugMenu::message(const InputEvent& event)
  {
    if (event.kind == EventKind::blur)
    {
      m_mouse_held = false;
      if (m_open)
        ImGui::GetIO().AddFocusEvent(false);
      return false;
    }
    if (!m_open && !(m_mouse_held && event.kind == EventKind::release && event.code == VK_LBUTTON))
      return false;
    auto& io = ImGui::GetIO();
    switch (event.kind)
    {
      case EventKind::keyDown:
      case EventKind::keyUp:
      {
        const bool down = event.kind == EventKind::keyDown;
        const auto key = key_for(event.code);
        if (key != ImGuiKey_None)
          io.AddKeyEvent(key, down);
        return down && event.code != VK_F3 && event.code != VK_F12 && event.code != VK_ESCAPE && typing();
      }
      case EventKind::text:
        io.AddInputCharacter(event.code);
        return true;
      case EventKind::leave:
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
        return true;
      case EventKind::move:
      case EventKind::wheel:
      case EventKind::press:
      case EventKind::release:
        io.AddMousePosEvent(event.x, event.y);
        if (event.kind == EventKind::wheel)
          io.AddMouseWheelEvent(0, event.turns);
        else if (event.kind != EventKind::move)
        {
          const bool down = event.kind == EventKind::press;
          if (event.code == VK_LBUTTON)
            m_mouse_held = down;
          io.AddMouseButtonEvent(event.code == VK_LBUTTON ? 0 : event.code == VK_RBUTTON ? 1 : 2, down);
        }
        return true;
      default:
        return false;
    }
  }

  void DebugMenu::new_frame(const RenderStats& stats)
  {
    auto& io = ImGui::GetIO();
    auto& state = *static_cast<MenuRenderer*>(io.BackendRendererUserData);
    if (!state.pipeline)
    {
      state.pipeline = make_pipeline(state.device);
      add_font(*io.Fonts);
    }
    const auto now = Clock::now();
    io.DeltaTime = m_first_frame ? 1.f / 60 : std::chrono::duration<float>(now - state.last).count();
    state.last = now;
    io.DisplaySize = {static_cast<float>(stats.width), static_cast<float>(stats.height)};
  }

  void DebugMenu::render(void* commandBuffer, void* encoder)
  {
    auto commands = (__bridge id<MTLCommandBuffer>)commandBuffer;
    auto pass = (__bridge id<MTLRenderCommandEncoder>)encoder;
    auto& state = *static_cast<MenuRenderer*>(ImGui::GetIO().BackendRendererUserData);
    const auto& draw = *ImGui::GetDrawData();
    for (auto* texture : *draw.Textures)
      if (texture->Status != ImTextureStatus_OK)
        update_texture(commands.device, *texture);
    if (!draw.TotalIdxCount)
      return;

    const size_t vertices = draw.TotalVtxCount * sizeof(ImDrawVert);
    const size_t bytes = vertices + draw.TotalIdxCount * sizeof(ImDrawIdx);
    auto& buffer = state.geometry[state.next];
    state.next ^= 1;
    if (buffer.length < bytes)
    {
      buffer = [commands.device newBufferWithLength:std::bit_ceil(bytes)
                                          options:MTLResourceStorageModeShared | MTLResourceCPUCacheModeWriteCombined];
      if (!buffer)
        throw std::runtime_error("Could not allocate debug geometry");
    }

    const auto size = draw.DisplaySize;
    [pass setViewport:MTLViewport{0, 0, size.x, size.y, 0, 1}];
    [pass setRenderPipelineState:state.pipeline];
    [pass setTriangleFillMode:MTLTriangleFillModeFill];
    [pass setCullMode:MTLCullModeNone];
    [pass setVertexBuffer:buffer offset:0 atIndex:0];
    [pass setVertexBytes:&size length:sizeof(size) atIndex:1];
    auto* dest = static_cast<unsigned char*>(buffer.contents);
    size_t base = 0, index = vertices;
    for (const auto* list : draw.CmdLists)
    {
      std::memcpy(dest + base * sizeof(ImDrawVert), list->VtxBuffer.Data, list->VtxBuffer.size_in_bytes());
      std::memcpy(dest + index, list->IdxBuffer.Data, list->IdxBuffer.size_in_bytes());
      for (const auto& cmd : list->CmdBuffer)
      {
        const auto& clip = cmd.ClipRect;
        const auto x = static_cast<NSUInteger>(std::clamp(clip.x, 0.f, size.x));
        const auto y = static_cast<NSUInteger>(std::clamp(clip.y, 0.f, size.y));
        const auto right = static_cast<NSUInteger>(std::clamp(clip.z, 0.f, size.x));
        const auto bottom = static_cast<NSUInteger>(std::clamp(clip.w, 0.f, size.y));
        if (right <= x || bottom <= y)
          continue;
        [pass setScissorRect:MTLScissorRect{x, y, right - x, bottom - y}];
        [pass setFragmentTexture:texture_for(cmd.GetTexID()) atIndex:0];
        [pass drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:cmd.ElemCount indexType:MTLIndexTypeUInt16
                        indexBuffer:buffer indexBufferOffset:index + cmd.IdxOffset * sizeof(ImDrawIdx)
                      instanceCount:1 baseVertex:base + cmd.VtxOffset baseInstance:0];
      }
      base += list->VtxBuffer.Size;
      index += list->IdxBuffer.size_in_bytes();
    }
  }
}
