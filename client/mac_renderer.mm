#import <AppKit/AppKit.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include "mac_window.hpp"
#include "mac_scene_shader.hpp"
#include "renderer_scene.hpp"

#include <bit>
#include <fstream>

namespace sky
{
  namespace
  {
    constexpr unsigned samples = 4;
    constexpr size_t frames = 2;
    constexpr MTLPixelFormat sceneFormat = MTLPixelFormatBGRA8Unorm_sRGB;
    constexpr MTLPixelFormat displayFormat = MTLPixelFormatBGRA8Unorm;
    constexpr MTLPixelFormat depthFormat = MTLPixelFormatDepth32Float;

    using Pipeline = id<MTLRenderPipelineState>;
    using Encoder = id<MTLRenderCommandEncoder>;
    using Image = id<MTLTexture>;

    enum class Blend
    {
      opaque,
      alpha,
      additive,
      premultiplied
    };

    struct Uploads
    {
      id<MTLCommandBuffer> submitted;
      Buffer instances;
      Image hud;
    };

    [[noreturn]] void fail(const char* operation, NSError* error)
    {
      throw std::runtime_error(std::string(operation) + ": " + error.localizedDescription.UTF8String);
    }

    void finish(id<MTLCommandBuffer> commands)
    {
      [commands waitUntilCompleted];
      if (commands.status == MTLCommandBufferStatusError)
        fail("render Metal frame", commands.error);
    }

    Buffer allocate(id<MTLDevice> device, size_t bytes, const void* initial = nullptr)
    {
      Buffer buffer = initial ? [device newBufferWithBytes:initial length:bytes options:MTLResourceStorageModeShared]
                              : [device newBufferWithLength:bytes options:MTLResourceStorageModeShared];
      if (!buffer)
        throw std::runtime_error("cannot allocate Metal geometry buffer");
      return buffer;
    }

    Image image(id<MTLDevice> device, NSUInteger width, NSUInteger height, MTLPixelFormat format, MTLTextureUsage usage,
                MTLStorageMode storage = MTLStorageModePrivate)
    {
      auto* d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:width height:height mipmapped:NO];
      d.storageMode = storage;
      d.usage = usage;
      if (storage == MTLStorageModeMemoryless)
      {
        d.textureType = MTLTextureType2DMultisample;
        d.sampleCount = samples;
      }
      Image result = [device newTextureWithDescriptor:d];
      if (!result)
        throw std::runtime_error("cannot allocate Metal render surface");
      return result;
    }

    Encoder begin(id<MTLCommandBuffer> commands, MTLRenderPassDescriptor* pass)
    {
      Encoder encoder = [commands renderCommandEncoderWithDescriptor:pass];
      if (!encoder)
        throw std::runtime_error("cannot begin Metal render pass");
      return encoder;
    }

    void write_capture(const Path& file, int width, int height, const char* pixels, size_t pitch)
    {
      std::array<char, 54> header{};
      const auto put = [&](size_t offset, auto value) { std::memcpy(header.data() + offset, &value, sizeof(value)); };
      const uint32_t row = uint32_t(width) * 4, bytes = row * uint32_t(height);
      put(0, uint16_t(0x4d42));
      put(2, uint32_t(header.size()) + bytes);
      put(10, uint32_t(header.size()));
      put(14, 40u);
      put(18, width);
      put(22, -height);
      put(26, uint16_t(1));
      put(28, uint16_t(32));
      put(34, bytes);
      std::ofstream out(file, std::ios::binary | std::ios::trunc);
      out.write(header.data(), header.size());
      if (pitch == row)
        out.write(pixels, bytes);
      else
        for (int y = 0; y < height && out; ++y)
          out.write(pixels + size_t(y) * pitch, row);
      out.close();
      if (!out)
        throw std::runtime_error("cannot write capture: " + file.string());
    }
  }

  Texture RenderScene::read_texture(const std::string& key, bool weights)
  {
    return load_texture(device, texturesRoot, key, weights);
  }

  VertexBuffer RenderScene::vertex_buffer(size_t count, const Vertex* initial)
  {
    const size_t bytes = count * sizeof(Vertex);
    return {allocate(device, initial ? bytes : frames * bytes, initial), initial ? 0 : bytes};
  }

  Buffer RenderScene::index_buffer(std::span<const uint32_t> indices)
  {
    return allocate(device, indices.size_bytes(), indices.data());
  }

  void RenderScene::material_buffer(MaterialBuffer& buffer, const DrawCB& cb, bool)
  {
    buffer = cb;
  }

  template<class Fill>
  void RenderScene::stream(const VertexBuffer& buffer, Fill fill)
  {
    auto* base = static_cast<uint8_t*>(buffer.data.contents);
    fill(reinterpret_cast<Vertex*>(base + frameSlot * buffer.frameBytes));
  }

  struct Renderer::State : RenderScene
  {
    id<MTLCommandQueue> queue;
    CAMetalLayer* layer;
    Pipeline shadow, cutout, opaque, transparent, additive, sky, marker, overlay;
    id<MTLDepthStencilState> zWrite, zRead;
    id<MTLSamplerState> sampler;
    Image shadowDepth, depth, color, offscreen;
    std::array<Uploads, frames> slots{};

    State(WindowHandle window, const Path& data, int w, int h);
    ~State();
    void pipelines();
    void resize(int w, int h);
    void geometry(Encoder encoder, const Pass& pass, size_t first, bool shadows = false);
    void world_pass(id<MTLCommandBuffer> commands, Image display, const Frame& f, const FrameCB& cb);
    void draw(const Frame& f, const Path& capture);
  };

  Renderer::State::State(WindowHandle window, const Path& data, int w, int h)
      : RenderScene(std::filesystem::canonical(data / "textures"))
  {
    device = MTLCreateSystemDefaultDevice();
    queue = [device newCommandQueue];
    if (!queue)
      throw std::runtime_error("cannot create Metal device and command queue");
    if (window && window->view)
    {
      NSView* view = (__bridge NSView*)window->view;
      layer = [CAMetalLayer layer];
      layer.device = device;
      layer.pixelFormat = displayFormat;
      layer.colorspace = NSColorSpace.sRGBColorSpace.CGColorSpace;
      layer.framebufferOnly = NO;
      layer.opaque = YES;
      layer.displaySyncEnabled = YES;
      layer.maximumDrawableCount = frames;
      view.layer = layer;
      view.wantsLayer = YES;
    }
    pipelines();
    resize(w, h);
    white = std::make_shared<Texture>(read_texture({}, false));
    if (const Path clips = data / "actors.anim"; std::filesystem::exists(clips))
      animator = std::make_unique<Animator>(clips);
    lighting = std::make_unique<Lighting>(device, data, [this](const std::string& key) { return texture(key)->texture; });
    debug.init((__bridge void*)device);
  }

  Renderer::State::~State()
  {
    for (const auto& slot : slots)
      [slot.submitted waitUntilCompleted];
  }

  void Renderer::State::pipelines()
  {
    NSString* source = [[NSString stringWithUTF8String:Lighting::shader()] stringByAppendingString:[NSString stringWithUTF8String:scene_shader]];
    NSError* error = nil;
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (!library)
      fail("compile scene shaders", error);
    const auto pipeline = [&](NSString* vs, NSString* ps, MTLPixelFormat format, Blend blend = Blend::opaque)
    {
      auto* d = [MTLRenderPipelineDescriptor new];
      d.vertexFunction = [library newFunctionWithName:vs];
      if (ps)
        d.fragmentFunction = [library newFunctionWithName:ps];
      d.rasterSampleCount = format == sceneFormat ? samples : 1;
      if (format != displayFormat)
        d.depthAttachmentPixelFormat = depthFormat;
      auto* target = d.colorAttachments[0];
      target.pixelFormat = format;
      if (blend != Blend::opaque)
      {
        target.blendingEnabled = YES;
        target.sourceRGBBlendFactor = blend == Blend::alpha ? MTLBlendFactorSourceAlpha : MTLBlendFactorOne;
        target.sourceAlphaBlendFactor = blend == Blend::additive ? MTLBlendFactorZero : MTLBlendFactorOne;
        target.destinationRGBBlendFactor = target.destinationAlphaBlendFactor =
          blend == Blend::additive ? MTLBlendFactorOne : MTLBlendFactorOneMinusSourceAlpha;
      }
      NSError* failure = nil;
      Pipeline result = [device newRenderPipelineStateWithDescriptor:d error:&failure];
      if (!result)
        fail("create scene pipeline", failure);
      return result;
    };
    shadow = pipeline(@"shadowVS", nil, MTLPixelFormatInvalid);
    cutout = pipeline(@"shadowVS", @"shadowPS", MTLPixelFormatInvalid);
    opaque = pipeline(@"sceneVS", @"scenePS", sceneFormat);
    transparent = pipeline(@"sceneVS", @"scenePS", sceneFormat, Blend::alpha);
    additive = pipeline(@"sceneVS", @"scenePS", sceneFormat, Blend::additive);
    sky = pipeline(@"screenVS", @"skyPS", sceneFormat);
    marker = pipeline(@"markerVS", @"markerPS", sceneFormat, Blend::alpha);
    overlay = pipeline(@"screenVS", @"hudPS", displayFormat, Blend::premultiplied);
    auto* z = [MTLDepthStencilDescriptor new];
    z.depthCompareFunction = MTLCompareFunctionLessEqual;
    z.depthWriteEnabled = YES;
    zWrite = [device newDepthStencilStateWithDescriptor:z];
    z.depthWriteEnabled = NO;
    zRead = [device newDepthStencilStateWithDescriptor:z];
    auto* wrap = [MTLSamplerDescriptor new];
    wrap.minFilter = wrap.magFilter = MTLSamplerMinMagFilterLinear;
    wrap.mipFilter = MTLSamplerMipFilterLinear;
    wrap.maxAnisotropy = 8;
    wrap.sAddressMode = wrap.tAddressMode = MTLSamplerAddressModeRepeat;
    sampler = [device newSamplerStateWithDescriptor:wrap];
    if (!zWrite || !zRead || !sampler)
      throw std::runtime_error("cannot create Metal depth and sampler states");
    shadowDepth = image(device, shadowSize, shadowSize, depthFormat, MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead);
  }

  void Renderer::State::resize(int w, int h)
  {
    if (width == w && height == h)
      return;
    width = std::max(w, 0);
    height = std::max(h, 0);
    color = depth = offscreen = nil;
    for (auto& slot : slots)
      slot.hud = nil;
    if (!width || !height)
      return;
    layer.drawableSize = CGSizeMake(width, height);
    color = image(device, width, height, sceneFormat, MTLTextureUsageRenderTarget, MTLStorageModeMemoryless);
    depth = image(device, width, height, depthFormat, MTLTextureUsageRenderTarget, MTLStorageModeMemoryless);
  }

  void Renderer::State::geometry(Encoder encoder, const Pass& pass, size_t first, bool shadows)
  {
    if (pass.transforms.empty())
      return;
    Buffer instances = slots[frameSlot].instances;
    std::memcpy(static_cast<Columns*>(instances.contents) + first, pass.transforms.data(), pass.transforms.size() * sizeof(Columns));
    [encoder setVertexBuffer:instances offset:0 atIndex:1];
    Pipeline previous = nil;
    for (const auto& draw : pass.batches)
    {
      const auto& m = *draw.mesh;
      Pipeline selected = shadows ? (m.cb.surface.x > 0 ? cutout : shadow) : (m.additive ? additive : m.blend ? transparent : opaque);
      if (previous != selected)
      {
        [encoder setRenderPipelineState:selected];
        previous = selected;
      }
      [encoder setVertexBuffer:m.vb.data offset:frameSlot * m.vb.frameBytes atIndex:0];
      if (!shadows)
      {
        [encoder setVertexBytes:&m.cb length:sizeof(m.cb) atIndex:3];
        [encoder setFragmentBytes:&m.cb length:sizeof(m.cb) atIndex:3];
        [encoder setFragmentTexture:(m.mask ? m.mask->texture : white->texture) atIndex:2];
      }
      if (selected != shadow)
        [encoder setFragmentTexture:m.texture->texture atIndex:0];
      [encoder drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                         indexCount:m.indexCount
                          indexType:MTLIndexTypeUInt32
                        indexBuffer:m.ib
                  indexBufferOffset:0
                      instanceCount:draw.count
                         baseVertex:0
                       baseInstance:first + draw.start];
    }
  }

  void Renderer::State::world_pass(id<MTLCommandBuffer> commands, Image display, const Frame& f, const FrameCB& cb)
  {
    auto* sunlight = [MTLRenderPassDescriptor renderPassDescriptor];
    sunlight.depthAttachment.texture = shadowDepth;
    sunlight.depthAttachment.loadAction = MTLLoadActionClear;
    sunlight.depthAttachment.storeAction = MTLStoreActionStore;
    sunlight.depthAttachment.clearDepth = 1;
    Encoder caster = begin(commands, sunlight);
    [caster setDepthStencilState:zWrite];
    [caster setDepthBias:2 slopeScale:1.25f clamp:0];
    [caster setVertexBytes:&cb length:sizeof(cb) atIndex:2];
    [caster setFragmentSamplerState:sampler atIndex:0];
    geometry(caster, casters, 0, true);
    [caster endEncoding];

    auto* scene = [MTLRenderPassDescriptor renderPassDescriptor];
    auto* output = scene.colorAttachments[0];
    output.texture = color;
    output.loadAction = MTLLoadActionDontCare;
    output.storeAction = MTLStoreActionMultisampleResolve;
    output.resolveTexture = [display newTextureViewWithPixelFormat:sceneFormat];
    if (!output.resolveTexture)
      throw std::runtime_error("cannot create sRGB Metal resolve target");
    scene.depthAttachment.texture = depth;
    scene.depthAttachment.loadAction = MTLLoadActionClear;
    scene.depthAttachment.storeAction = MTLStoreActionDontCare;
    scene.depthAttachment.clearDepth = 1;
    scene.visibilityResultBuffer = lighting->probe();
    Encoder encoder = begin(commands, scene);
    [encoder setVertexBytes:&cb length:sizeof(cb) atIndex:2];
    [encoder setFragmentBytes:&cb length:sizeof(cb) atIndex:2];
    [encoder setFragmentSamplerState:sampler atIndex:0];
    [encoder setFragmentTexture:shadowDepth atIndex:1];
    lighting->bind(encoder, f.camera, f.seconds);
    [encoder setDepthStencilState:zWrite];
    if (debug.wireframe())
      [encoder setTriangleFillMode:MTLTriangleFillModeLines];
    geometry(encoder, visible, casters.transforms.size());
    [encoder setTriangleFillMode:MTLTriangleFillModeFill];
    [encoder setDepthStencilState:zRead];
    [encoder setRenderPipelineState:sky];
    [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    if (debug.wireframe())
      [encoder setTriangleFillMode:MTLTriangleFillModeLines];
    geometry(encoder, translucent, casters.transforms.size() + visible.transforms.size());
    lighting->effects(encoder, commands, f.camera, {cb.forward.x, cb.forward.y, cb.forward.z}, f.seconds, dust);
    if (!debug.hideHud() && f.mode == "race" && !f.gates.empty())
    {
      [encoder setTriangleFillMode:MTLTriangleFillModeFill];
      [encoder setDepthStencilState:zRead];
      [encoder setRenderPipelineState:marker];
      gates(f, Frustum(cb.vp), [&](const DrawCB& gate)
      {
        [encoder setVertexBytes:&gate length:sizeof(gate) atIndex:3];
        [encoder setFragmentBytes:&gate length:sizeof(gate) atIndex:3];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:(128 + 1) * 2];
      });
    }
    [encoder endEncoding];
  }

  void Renderer::State::draw(const Frame& f, const Path& capture)
  {
    if (!width || !height)
    {
      if (!capture.empty())
        throw std::runtime_error("cannot capture a minimized viewport");
      return;
    }
    auto& slot = slots[frameSlot];
    finish(slot.submitted);
    slot.submitted = nil;
    const FrameCB cb = prepare(f, width, height, false, samples);
    const size_t count = visible.transforms.size() + casters.transforms.size() + translucent.transforms.size();
    if (slot.instances.length < count * sizeof(Columns))
      slot.instances = allocate(device, std::bit_ceil(count) * sizeof(Columns));
    id<CAMetalDrawable> drawable = [layer nextDrawable];
    if (!drawable && !offscreen)
      offscreen = image(device, width, height, displayFormat, MTLTextureUsageRenderTarget | MTLTextureUsagePixelFormatView);
    Image display = drawable ? drawable.texture : offscreen;
    id<MTLCommandBuffer> commands = [queue commandBuffer];
    world_pass(commands, display, f, cb);

    ui::begin_input(width, height);
    if (!debug.hideHud())
    {
      paint(f);
      if (!slot.hud)
        slot.hud = image(device, width, height, displayFormat, MTLTextureUsageShaderRead, MTLStorageModeShared);
      [slot.hud replaceRegion:MTLRegionMake2D(0, 0, width, height) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:size_t(width) * 4];
    }
    ui::end_input();
    auto* pass = [MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture = display;
    pass.colorAttachments[0].loadAction = MTLLoadActionLoad;
    pass.colorAttachments[0].storeAction = MTLStoreActionStore;
    Encoder encoder = begin(commands, pass);
    if (!debug.hideHud())
    {
      [encoder setRenderPipelineState:overlay];
      [encoder setFragmentTexture:slot.hud atIndex:0];
      [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    }
    if (debug.visible())
      debug.render((__bridge void*)commands, (__bridge void*)encoder);
    [encoder endEncoding];
    Buffer readback = nil;
    const size_t pitch = (size_t(width) * 4 + 255) & ~size_t(255);
    if (!capture.empty())
    {
      readback = allocate(device, pitch * size_t(height));
      id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
      if (!blit)
        throw std::runtime_error("cannot begin Metal capture");
      [blit copyFromTexture:display
                sourceSlice:0
                sourceLevel:0
               sourceOrigin:MTLOriginMake(0, 0, 0)
                 sourceSize:MTLSizeMake(width, height, 1)
                   toBuffer:readback
          destinationOffset:0
     destinationBytesPerRow:pitch
   destinationBytesPerImage:0];
      [blit endEncoding];
    }
    if (drawable)
      [commands presentDrawable:drawable];
    [commands commit];
    slot.submitted = commands;
    frameSlot = (frameSlot + 1) % frames;
    if (readback)
    {
      finish(commands);
      write_capture(capture, width, height, static_cast<const char*>(readback.contents), pitch);
    }
  }

  Renderer::Renderer(WindowHandle window, const Path& data, int width, int height)
  {
    @autoreleasepool
    {
      m_state = new State(window, data, width, height);
    }
  }

  Renderer::~Renderer()
  {
    delete m_state;
  }

  void Renderer::resize(int width, int height)
  {
    @autoreleasepool
    {
      m_state->resize(width, height);
    }
  }

  void Renderer::setScene(const Scene& scene, const std::string& space)
  {
    @autoreleasepool
    {
      m_state->set_scene(scene, space);
    }
  }

  void Renderer::setModel(const std::string& key, const Scene& model)
  {
    @autoreleasepool
    {
      m_state->models.insert_or_assign(key, m_state->upload(model));
    }
  }

  void Renderer::setOverlay(Overlay overlay)
  {
    m_state->panels = std::move(overlay);
  }

  void Renderer::draw(const Frame& frame, const Path& capture)
  {
    @autoreleasepool
    {
      m_state->draw(frame, capture);
    }
  }
}
