//
// Created by carlo on 2024-10-10.
//

#ifndef IMGUI_RENDERER_HPP
#define IMGUI_RENDERER_HPP
#include "CodeCuda.cuh"
#include <imgui_internal.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace rendering
{
namespace ed = ax::NodeEditor;

namespace imgui_renderer_ui
{
struct Fonts
{
	ImFont *body    = nullptr;
	ImFont *strong  = nullptr;
};

inline bool Drag_Logarithmic_Float(const char *label, float *value, float min_value, float max_value,
                                   const char *format)
{
	// ImGui divides logarithmic drag speed by the range to get the fraction moved per pixel.
	const float speed = (max_value - min_value) * 0.004f;
	return ImGui::DragFloat(label, value, speed, min_value, max_value, format,
	                        ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
}

inline float Position_Drag_Speed(float coordinate, float minimum_speed)
{
	return std::max(minimum_speed, std::abs(coordinate) * 0.005f);
}

inline void Drag_Position(const char *id, glm::vec3 &position)
{
	ImGui::BeginGroup();
	ImGui::PushID(id);
	ImGui::PushMultiItemsWidths(3, ImGui::CalcItemWidth());
	for (int axis = 0; axis < 3; ++axis)
	{
		if (axis > 0)
		{
			ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
		}

		ImGui::PushID(axis);
		float &coordinate = position[axis];
		ImGui::DragFloat("", &coordinate, Position_Drag_Speed(coordinate, 0.001f));
		ImGui::PopID();
		ImGui::PopItemWidth();
	}
	ImGui::PopID();
	ImGui::EndGroup();
}

inline void Drag_Grid_Position(const char *label, int &coordinate, int max_coordinate)
{
	const float speed = Position_Drag_Speed(static_cast<float>(coordinate), 0.25f);
	ImGui::DragInt(label, &coordinate, speed, 0, max_coordinate, "%d",
	               ImGuiSliderFlags_AlwaysClamp);
}

inline void Camera_Speed_Slider(Camera &camera)
{
	ImGui::SliderFloat("Camera Speed", &camera.movement_speed, Camera::min_movement_speed,
	                   Camera::max_movement_speed, "%.3f",
	                   ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
}

inline ImVec4 With_Alpha(const ImVec4 &color, float alpha)
{
	return ImVec4(color.x, color.y, color.z, alpha);
}

inline ImVec4 Accent_Color()
{
	return ImVec4(0.22f, 0.45f, 0.74f, 1.00f);
}

inline ImVec4 Success_Color()
{
	return ImVec4(0.78f, 0.82f, 0.74f, 1.00f);
}

inline ImVec4 Raised_Surface_Color()
{
	return ImVec4(0.030f, 0.037f, 0.048f, 1.0f);
}

inline Fonts Configure_Fonts(const std::string &resources_path)
{
	const std::string fonts_path  = resources_path + "\\Fonts\\Open_Sans\\static\\";
	const std::string regular_ttf = fonts_path + "OpenSans-Regular.ttf";
	const std::string bold_ttf    = fonts_path + "OpenSans-Bold.ttf";

	ImGuiIO &io = ImGui::GetIO();
	io.Fonts->Clear();

	Fonts fonts{};
	if (std::filesystem::exists(regular_ttf))
	{
		fonts.body = io.Fonts->AddFontFromFileTTF(regular_ttf.c_str(), 16.0f);
	}
	if (!fonts.body)
	{
		fonts.body = io.Fonts->AddFontDefault();
	}

	if (std::filesystem::exists(bold_ttf))
	{
		fonts.strong = io.Fonts->AddFontFromFileTTF(bold_ttf.c_str(), 16.0f);
	}
	if (!fonts.strong)
	{
		fonts.strong = fonts.body;
	}

	io.FontDefault = fonts.body;
	io.Fonts->Build();
	return fonts;
}

inline void Apply_Debugger_Theme()
{
	ImGuiStyle &style = ImGui::GetStyle();
	ImGui::StyleColorsDark(&style);

	style.WindowPadding            = ImVec2(9.0f, 8.0f);
	style.FramePadding             = ImVec2(7.0f, 4.0f);
	style.CellPadding              = ImVec2(6.0f, 4.0f);
	style.ItemSpacing              = ImVec2(7.0f, 6.0f);
	style.ItemInnerSpacing         = ImVec2(6.0f, 4.0f);
	style.IndentSpacing            = 16.0f;
	style.ScrollbarSize            = 10.0f;
	style.GrabMinSize              = 8.0f;
	style.WindowBorderSize         = 0.0f;
	style.ChildBorderSize          = 1.0f;
	style.PopupBorderSize          = 1.0f;
	style.FrameBorderSize          = 0.0f;
	style.TabBorderSize            = 0.0f;
	style.TabBarBorderSize         = 1.0f;
	style.TabBarOverlineSize       = 2.0f;
	style.DockingSeparatorSize     = 2.0f;
	style.WindowRounding           = 0.0f;
	style.ChildRounding            = 0.0f;
	style.FrameRounding            = 0.0f;
	style.PopupRounding            = 0.0f;
	style.ScrollbarRounding        = 0.0f;
	style.GrabRounding             = 0.0f;
	style.TabRounding              = 0.0f;
	style.SeparatorTextBorderSize  = 1.0f;
	style.SeparatorTextPadding     = ImVec2(0.0f, 6.0f);
	style.WindowMenuButtonPosition = ImGuiDir_None;
	style.ColorButtonPosition      = ImGuiDir_Right;

	const ImVec4 accent = Accent_Color();
	const ImVec4 canvas(0.017f, 0.021f, 0.028f, 1.0f);
	const ImVec4 inset(0.011f, 0.014f, 0.019f, 1.0f);
	const ImVec4 field = Raised_Surface_Color();
	const ImVec4 hovered(0.045f, 0.055f, 0.070f, 1.0f);
	const ImVec4 selected(0.043f, 0.073f, 0.113f, 1.0f);
	const ImVec4 border(0.047f, 0.056f, 0.070f, 1.0f);
	ImVec4 *colors = style.Colors;

	colors[ImGuiCol_Text]                      = ImVec4(0.83f, 0.87f, 0.92f, 1.0f);
	colors[ImGuiCol_TextDisabled]              = ImVec4(0.34f, 0.39f, 0.46f, 1.0f);
	colors[ImGuiCol_WindowBg]                  = canvas;
	colors[ImGuiCol_ChildBg]                   = inset;
	colors[ImGuiCol_PopupBg]                   = canvas;
	colors[ImGuiCol_Border]                    = border;
	colors[ImGuiCol_BorderShadow]              = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	colors[ImGuiCol_FrameBg]                   = field;
	colors[ImGuiCol_FrameBgHovered]            = hovered;
	colors[ImGuiCol_FrameBgActive]             = selected;
	colors[ImGuiCol_TitleBg]                   = inset;
	colors[ImGuiCol_TitleBgActive]             = field;
	colors[ImGuiCol_TitleBgCollapsed]          = inset;
	colors[ImGuiCol_MenuBarBg]                 = canvas;
	colors[ImGuiCol_ScrollbarBg]               = inset;
	colors[ImGuiCol_ScrollbarGrab]             = ImVec4(0.077f, 0.090f, 0.111f, 1.0f);
	colors[ImGuiCol_ScrollbarGrabHovered]      = ImVec4(0.117f, 0.138f, 0.168f, 1.0f);
	colors[ImGuiCol_ScrollbarGrabActive]       = colors[ImGuiCol_ScrollbarGrabHovered];
	colors[ImGuiCol_CheckMark]                 = accent;
	colors[ImGuiCol_SliderGrab]                = ImVec4(0.13f, 0.25f, 0.40f, 1.0f);
	colors[ImGuiCol_SliderGrabActive]          = accent;
	colors[ImGuiCol_Button]                    = field;
	colors[ImGuiCol_ButtonHovered]             = hovered;
	colors[ImGuiCol_ButtonActive]              = selected;
	colors[ImGuiCol_Header]                    = selected;
	colors[ImGuiCol_HeaderHovered]             = hovered;
	colors[ImGuiCol_HeaderActive]              = selected;
	colors[ImGuiCol_Separator]                 = border;
	colors[ImGuiCol_SeparatorHovered]          = accent;
	colors[ImGuiCol_SeparatorActive]           = accent;
	colors[ImGuiCol_ResizeGrip]                = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	colors[ImGuiCol_ResizeGripHovered]         = With_Alpha(accent, 0.65f);
	colors[ImGuiCol_ResizeGripActive]          = accent;
	colors[ImGuiCol_Tab]                       = inset;
	colors[ImGuiCol_TabHovered]                = hovered;
	colors[ImGuiCol_TabSelected]               = field;
	colors[ImGuiCol_TabSelectedOverline]       = accent;
	colors[ImGuiCol_TabDimmed]                 = inset;
	colors[ImGuiCol_TabDimmedSelected]         = field;
	colors[ImGuiCol_TabDimmedSelectedOverline] = With_Alpha(accent, 0.60f);
	colors[ImGuiCol_DockingEmptyBg]            = inset;
	colors[ImGuiCol_DockingPreview]            = With_Alpha(accent, 0.50f);
	colors[ImGuiCol_PlotLines]                 = accent;
	colors[ImGuiCol_PlotHistogram]             = accent;
	colors[ImGuiCol_PlotLinesHovered]          = colors[ImGuiCol_Text];
	colors[ImGuiCol_PlotHistogramHovered]      = colors[ImGuiCol_Text];
	colors[ImGuiCol_TableHeaderBg]             = field;
	colors[ImGuiCol_TableBorderStrong]         = border;
	colors[ImGuiCol_TableBorderLight]          = With_Alpha(border, 0.60f);
	colors[ImGuiCol_TableRowBg]                = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	colors[ImGuiCol_TableRowBgAlt]             = ImVec4(1.0f, 1.0f, 1.0f, 0.012f);
	colors[ImGuiCol_TextSelectedBg]            = With_Alpha(accent, 0.30f);
	colors[ImGuiCol_NavHighlight]              = accent;
	colors[ImGuiCol_ModalWindowDimBg]          = ImVec4(0.0f, 0.0f, 0.0f, 0.65f);
}

inline bool Section_Header(const char *label, ImGuiTreeNodeFlags flags = 0)
{
	ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
	const bool open = ImGui::CollapsingHeader(label, flags);
	ImGui::PopStyleColor();
	return open;
}
}        // namespace imgui_renderer_ui

class Imgui_Renderer
{
  public:
	struct Imgui_Dsets_Array
	{
		~Imgui_Dsets_Array() = default;
		Imgui_Dsets_Array(engine::Core *core, engine::Descriptor_Allocator *descriptor_allocator)
		{
			this->core                = core;
			this->descriptor_allocator = descriptor_allocator;
		}
		void Add_Set(std::string name)
		{
			if (indexes.contains(name))
			{
				return;
			}
			engine::Descriptor_Layout_Builder builder;
			builder.Add_Binding(0, vk::DescriptorType::eCombinedImageSampler);
			auto dst_layout = builder.Build_Bindings(core->logical_device.get(), vk::ShaderStageFlagBits::eFragment);
			auto dset      = descriptor_allocator->Allocate(core->logical_device.get(), dst_layout.get());
			indexes.try_emplace(name, dsets.size());
			descriptor_set_layouts.emplace_back(std::move(dst_layout));
			dsets.emplace_back(std::move(dset));
		}
		vk::DescriptorSet Get_Dset_By_Name(std::string name)
		{
			return dsets.at(indexes.at(name)).get();
		}
		vk::DescriptorSetLayout Get_Layout_By_Name(std::string name)
		{
			return descriptor_set_layouts.at(indexes.at(name)).get();
		}

		engine::Core                                      *core                = nullptr;
		engine::Descriptor_Allocator                       *descriptor_allocator = nullptr;
		std::map<std::string, int>                 indexes;
		std::vector<vk::UniqueDescriptorSet>       dsets;
		std::vector<vk::UniqueDescriptorSetLayout> descriptor_set_layouts;
	};
	Imgui_Renderer(engine::Render_Graph *render_graph, ::Window_Provider *window_provider, std::map<std::string, std::unique_ptr<Base_Renderer>> &renderers)
	{
		this->core        = render_graph->core;
		this->render_graph = render_graph;
		this->renderers   = &renderers;

		for (const auto& entry : renderers)
		{
			if (auto* renderer = dynamic_cast<rendering::Cfd_Renderer*>(entry.second.get()))
			{
				this->cfd_renderer = renderer;
				break;
			}
		}

		if (renderers.contains("ClusterRenderer"))
		{
			this->cluster_renderer = dynamic_cast<rendering::Cluster_Renderer *>(renderers.at("ClusterRenderer").get());
		}
		if (renderers.contains("FlatRenderer"))
		{
			this->flat_renderer = dynamic_cast<rendering::Flat_Renderer *>(renderers.at("FlatRenderer").get());
		}
		if (renderers.contains("GSRenderer"))
		{
			this->gs_renderer = dynamic_cast<rendering::Gs_Renderer *>(renderers.at("GSRenderer").get());
		}
		this->window_provider = window_provider;

		std::vector<engine::Descriptor_Allocator::Pool_Size_Ratio> pool_size_ratios = {
		    {vk::DescriptorType::eSampler, 1},
		    {vk::DescriptorType::eCombinedImageSampler, 1},
		    {vk::DescriptorType::eSampledImage, 1},
		    {vk::DescriptorType::eStorageImage, 1},
		    {vk::DescriptorType::eUniformTexelBuffer, 1},
		    {vk::DescriptorType::eStorageTexelBuffer, 1},
		    {vk::DescriptorType::eUniformBuffer, 1},
		    {vk::DescriptorType::eStorageBuffer, 1},
		    {vk::DescriptorType::eUniformBufferDynamic, 1},
		    {vk::DescriptorType::eStorageBufferDynamic, 1},
		    {vk::DescriptorType::eInputAttachment, 1}};
		descriptor_allocator.Begin_Pool(core->logical_device.get(), 1000, pool_size_ratios);

		this->dsets_arrays = std::make_unique<Imgui_Dsets_Array>(core, &descriptor_allocator);

		ImGui::CreateContext();
		ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;

		ImGui_ImplGlfw_InitForVulkan(window_provider->window, true);

		ImGui_ImplVulkan_InitInfo init_info = {};
		init_info.Instance                  = core->instance.get();
		init_info.PhysicalDevice            = core->physical_device;
		init_info.Device                    = core->logical_device.get();
		init_info.Queue                     = core->queue_worker_manager->Get_Worker_Queue("UI")->queue_handle;
		init_info.QueueFamily               = core->queue_worker_manager->Get_Worker_Queue("UI")->family_index;
		init_info.DescriptorPool            = descriptor_allocator.pool.get();
		init_info.MinImageCount             = 3;
		init_info.ImageCount                = 3;
		init_info.UseDynamicRendering       = true;

		init_info.PipelineRenderingCreateInfo                         = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
		init_info.PipelineRenderingCreateInfo.colorAttachmentCount    = 1;
		imgui_swapchain_format                                         = static_cast<VkFormat>(core->swapchain_ref->Get_Format());
		init_info.PipelineRenderingCreateInfo.pColorAttachmentFormats = &imgui_swapchain_format;

		init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;

		Set_Style();

		ImGui_ImplVulkan_Init(&init_info);

		ImGui_ImplVulkan_CreateFontsTexture();

		ed::Config config;
		config.SettingsFile = "Simple.json";
		m_context           = ed::CreateEditor(&config);
		ed::SetCurrentEditor(m_context);
		auto &node_style = ed::GetStyle();
		node_style.NodeRounding = 0.0f;
		node_style.PinRounding = 0.0f;
		node_style.GroupRounding = 0.0f;
		node_style.Colors[ed::StyleColor_Bg] = ImGui::GetStyleColorVec4(ImGuiCol_ChildBg);
		node_style.Colors[ed::StyleColor_NodeBg] = ImGui::GetStyleColorVec4(ImGuiCol_FrameBg);
		node_style.Colors[ed::StyleColor_NodeBorder] = ImGui::GetStyleColorVec4(ImGuiCol_Border);
		node_style.Colors[ed::StyleColor_SelNodeBorder] = imgui_renderer_ui::Accent_Color();
		ed::SetCurrentEditor(nullptr);

		std::string resources_path = systems::Os::Get_Instance()->Get_Engine_Resources_Path();
		std::string file_name      = resources_path + "\\Images\\f3.png";
	}
	ed::EditorContext *m_context = nullptr;
	void               Start_Node_Editor()
	{
		ed::SetCurrentEditor(m_context);
		node_editor.Init(render_graph, window_provider);
		node_editor.Draw();
		ed::SetCurrentEditor(nullptr);
	}

	void Render_Frame(vk::CommandBuffer command_buffer, vk::ImageView &image_view_handle)
	{
		buffer_inspection_requested = false;
		curr_command_buffer                = &command_buffer;
		static bool simulation_action_fail = false;
		auto        run_simulation_action  = [](CodeCuda::C_Res result) {
            simulation_action_fail = result != CodeCuda::C_Res::OK;
		};
		if (!color_animator.stop)
		{
			if (const std::vector<glm::vec4> *frame = color_animator.Use_Cpu_Frame())
			{
				run_simulation_action(CodeCuda::FluidSimulation::C_MapImageToSmoke(
				    static_cast<int>(color_animator.animation_info.sprite_size_px.x),
				    static_cast<int>(color_animator.animation_info.sprite_size_px.y),
				    4,
				    const_cast<glm::vec4 *>(frame->data())));
			}
		}
		if (!emitters.empty())
		{
			auto *cuda_node = render_graph->Get_Node("cuda_smoke_node");
			if (!cuda_node || !cuda_node->cuda_pipeline || !cuda_node->cuda_pipeline->context)
			{
				simulation_action_fail = true;
			}
			else
			{
				for (const auto &active_emitter : emitters)
				{
					run_simulation_action(CodeCuda::FluidSimulation::C_AddVelocityGPU(
					    active_emitter.x_pos, active_emitter.y_pos, active_emitter.radius,
					    active_emitter.velocity.x, active_emitter.velocity.y,
					    cuda_node->cuda_pipeline->context));
					run_simulation_action(CodeCuda::FluidSimulation::C_AddSmokeGPU(
					    active_emitter.x_pos, active_emitter.y_pos, active_emitter.radius,
					    active_emitter.color.x, active_emitter.color.y,
					    active_emitter.color.z, active_emitter.color.w,
					    cuda_node->cuda_pipeline->context));
				}
			}
		}
		ImGui_ImplVulkan_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		Render_Debugger_Window();

		ImGui::Render();
		engine::Attachment_Info vk_attachment_info = engine::Get_Color_Attachment_Info(Blend_Configs::B_Opaque, glm::vec4(0.0f), core->swapchain_ref->Get_Format(), vk::AttachmentLoadOp::eLoad);
		vk_attachment_info.vk_attachment_info.setImageView(image_view_handle);

		std::vector<vk::RenderingAttachmentInfo> attachment_infos = {vk_attachment_info.vk_attachment_info};
		vk::RenderingAttachmentInfo              depth_attachment;

		dynamic_render_pass.Set_Render_Info_Unsafe(attachment_infos, window_provider->Get_Window_Size(), &depth_attachment);

		for (int i = 0; i < image_views_to_recover.size(); ++i)
		{
			Transition_Image(image_views_to_recover[i]->image_metadata, Layout_Patterns::Graphics_Read, image_views_to_recover[i]->Get_Subresource_Range(), command_buffer);
		}

		command_buffer.beginRendering(dynamic_render_pass.render_info);
		ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), command_buffer);
		command_buffer.endRendering();

		for (int i = 0; i < image_views_to_recover.size(); ++i)
		{
			Transition_Image(image_views_to_recover[i]->image_metadata, layout_patterns_to_recover[i], image_views_to_recover[i]->Get_Subresource_Range(), command_buffer);
		}

		image_views_to_recover.clear();
		layout_patterns_to_recover.clear();
	}
	enum class Debugger_Page
	{
		Render_Graph,
		Engine,
		Textures,
		Buffers,
		Fluid_Simulation,
		Voxel_Grid,
		Cluster_Renderer,
		Radiance_Cascades,
		Gaussian_Splatting,
		Profiler
	};

	static constexpr Debugger_Page debugger_pages[] = {
	    Debugger_Page::Render_Graph, Debugger_Page::Engine, Debugger_Page::Textures,
	    Debugger_Page::Buffers, Debugger_Page::Fluid_Simulation, Debugger_Page::Voxel_Grid,
	    Debugger_Page::Cluster_Renderer, Debugger_Page::Radiance_Cascades,
	    Debugger_Page::Gaussian_Splatting, Debugger_Page::Profiler};

	const char *Get_Debugger_Page_Title(Debugger_Page page) const
	{
		switch (page)
		{
			case Debugger_Page::Render_Graph:         return "Render graph";
			case Debugger_Page::Engine:               return "Engine overview";
			case Debugger_Page::Textures:             return "Texture inspector";
			case Debugger_Page::Buffers:              return "Buffer inspector";
			case Debugger_Page::Fluid_Simulation:     return "Fluid simulation";
			case Debugger_Page::Voxel_Grid:           return "Voxel grid";
			case Debugger_Page::Cluster_Renderer:     return "Cluster renderer";
			case Debugger_Page::Radiance_Cascades:    return "Radiance cascades";
			case Debugger_Page::Gaussian_Splatting:  return "Gaussian splatting";
			case Debugger_Page::Profiler:            return "Performance";
		}
		return "Engine";
	}

	void Render_Application_Header()
	{
		const float height = ImGui::GetTextLineHeight() + 2.0f * ImGui::GetStyle().WindowPadding.y;
		if (ImGui::BeginChild("##application_header", ImVec2(0.0f, height), ImGuiChildFlags_AlwaysUseWindowPadding,
		                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
		{
			const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
			ImGui::PushFont(fonts.strong);
			ImGui::TextUnformatted("CodeVK");
			ImGui::PopFont();

			const float fps = ImGui::GetIO().Framerate;
			char timing[48];
			std::snprintf(timing, sizeof(timing), "%.0f FPS   %.2f ms", fps, fps > 0.0f ? 1000.0f / fps : 0.0f);
			const float timing_start = right - ImGui::CalcTextSize(timing).x;
			const float title_end = ImGui::GetItemRectMax().x - ImGui::GetWindowPos().x;
			if (timing_start > title_end + ImGui::GetStyle().ItemSpacing.x)
			{
				ImGui::SameLine();
				ImGui::SetCursorPosX(timing_start);
				ImGui::TextDisabled("%s", timing);
			}
		}
		ImGui::EndChild();
	}

	bool Is_Debugger_Page_Available(Debugger_Page page) const
	{
		switch (page)
		{
			case Debugger_Page::Voxel_Grid:
				return cfd_renderer != nullptr;
			case Debugger_Page::Cluster_Renderer:
				return cluster_renderer != nullptr;
			case Debugger_Page::Radiance_Cascades:
				return flat_renderer != nullptr;
			case Debugger_Page::Gaussian_Splatting:
				return gs_renderer != nullptr;
			default:
				return true;
		}
	}

	void Render_Debugger_Page(Debugger_Page page)
	{
		switch (page)
		{
			case Debugger_Page::Render_Graph:
				Start_Node_Editor();
				break;
			case Debugger_Page::Engine:
				Display_Engine_Info();
				break;
			case Debugger_Page::Textures:
				Display_All_Textures();
				break;
			case Debugger_Page::Buffers:
				Display_All_Buffers();
				break;
			case Debugger_Page::Fluid_Simulation:
				Fluid_Sim_Info();
				break;
			case Debugger_Page::Voxel_Grid:
				Voxel_Projection_Info();
				Lattice_Info();
				break;
			case Debugger_Page::Cluster_Renderer:
				if (cluster_renderer)
				{
					Cluster_Renderer_Info();
				}
				break;
			case Debugger_Page::Radiance_Cascades:
				if (flat_renderer)
				{
					R_Cascades_Info();
				}
				break;
			case Debugger_Page::Gaussian_Splatting:
				if (gs_renderer)
				{
					Gs_Renderer_Info();
				}
				break;
			case Debugger_Page::Profiler:
				Render_Graph_Profiler();
				break;
		}
	}

	enum class Voxel_Gizmo_Mode
	{
		Move,
		Cell_Size,
		Cell_Count
	};

	struct Voxel_Gizmo_Drag
	{
		ImGuiID id = 0;
		int axis = 0;
		glm::vec2 mouse_start{};
		glm::vec2 world_per_pixel{};
		Pc_Voxel_Grid start{};
		uint32_t max_cell_count = 4096;
	};

	uint64_t Max_Voxel_Cells() const
	{
		return core->physical_device.getProperties().limits.maxStorageBufferRange / sizeof(uint32_t);
	}

	void Set_Voxel_Grid_Dimensions(glm::uvec3 dimensions)
	{
		auto& voxel_grid = cfd_renderer->voxel_grid;
		auto& grid = voxel_grid.pc_voxel_grid;
		if (dimensions == grid.dimensions)
			return;

		Pc_Voxel_Grid next = grid;
		next.dimensions = dimensions;
		if (!next.Is_Valid() || next.Get_Size() > Max_Voxel_Cells())
			return;

		auto* resources = render_graph->resources_manager;
		const vk::DeviceSize bytes = next.Get_Size() * sizeof(uint32_t);
		const auto* buffer = resources->Get_Buff_From_Name(voxel_grid.name);
		if (bytes > buffer->device_size)
		{
			// Queue growth for Prepare_Rendering before the next voxelizer dispatch.
			resources->Set_Buffer(voxel_grid.name, bytes, sizeof(uint32_t), nullptr);
		}

		const int slice_axis = next.plane_selected == glm::uvec3(0, 1, 1) ? 0 :
		                       (next.plane_selected == glm::uvec3(1, 0, 1) ? 1 : 2);
		next.selected_dimension_offset = std::min(next.selected_dimension_offset, dimensions[slice_axis] - 1u);
		grid = next;
	}

	void Render_Voxel_Gizmo_Toolbar()
	{
		ImGui::Checkbox("Voxel gizmo", &voxel_gizmo_visible);
		if (!voxel_gizmo_visible)
			return;

		const char* modes[] = {"Move", "Cell size", "Cell count"};
		for (int index = 0; index < IM_ARRAYSIZE(modes); ++index)
		{
			const auto mode = static_cast<Voxel_Gizmo_Mode>(index);
			ImGui::SameLine();
			const bool selected = voxel_gizmo_mode == mode;
			ImGui::PushStyleColor(ImGuiCol_Button, selected ? ImGui::GetStyleColorVec4(ImGuiCol_Header) :
			                                         ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			if (ImGui::SmallButton(modes[index]))
				voxel_gizmo_mode = mode;
			if (mode == Voxel_Gizmo_Mode::Cell_Size)
				ImGui::SetItemTooltip("Change the shared size of the cubic cells.");
			ImGui::PopStyleColor();
		}
	}

	void Update_Voxel_Gizmo_Drag()
	{
		auto& drag = voxel_gizmo_drag;
		if (drag.id == 0)
			return;
		if (ImGui::GetActiveID() != drag.id)
		{
			drag.id = 0;
			return;
		}

		ImGui::KeepAliveID(drag.id);
		const ImVec2 mouse = ImGui::GetMousePos();
		const float delta = glm::dot(glm::vec2(mouse.x, mouse.y) - drag.mouse_start, drag.world_per_pixel);
		auto& grid = cfd_renderer->voxel_grid.pc_voxel_grid;
		if (ImGui::IsMousePosValid(&mouse) && std::isfinite(delta))
		{
			Pc_Voxel_Grid next = grid;
			switch (voxel_gizmo_mode)
			{
				case Voxel_Gizmo_Mode::Move:
					next.origin[drag.axis] = drag.start.origin[drag.axis] + delta;
					break;
				case Voxel_Gizmo_Mode::Cell_Size:
					next.cell_size = std::clamp(drag.start.cell_size + delta / drag.start.dimensions[drag.axis],
					                            0.0001f, 10000.0f);
					break;
				case Voxel_Gizmo_Mode::Cell_Count:
					const float count = std::round(drag.start.dimensions[drag.axis] + delta / drag.start.cell_size);
					next.dimensions[drag.axis] = static_cast<uint32_t>(
					    std::clamp(count, 1.0f, float(drag.max_cell_count)));
					break;
			}
			if (voxel_gizmo_mode == Voxel_Gizmo_Mode::Cell_Count)
				Set_Voxel_Grid_Dimensions(next.dimensions);
			else if (next.Is_Valid())
				grid = next;
		}

		if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
		{
			ImGui::ClearActiveID();
			drag.id = 0;
		}
	}

	void Render_Voxel_Gizmo()
	{
		const auto& grid = cfd_renderer->voxel_grid.pc_voxel_grid;
		if (!grid.Is_Valid())
			return;

		const ImRect viewport(scene_viewport_min, scene_viewport_max);
		const glm::vec2 half_viewport(viewport.GetWidth() * 0.5f, viewport.GetHeight() * 0.5f);
		const glm::vec3 center = grid.origin + (glm::vec3(grid.dimensions) - 1.0f) * (grid.cell_size * 0.5f);
		const glm::mat4 view_projection = cluster_renderer->camera.Get_View_Proj();
		const glm::vec4 clip = view_projection * glm::vec4(center, 1.0f);
		if (!(clip.w > 0.0f && clip.z >= 0.0f && clip.z <= clip.w))
			return;

		const glm::vec2 ndc = glm::vec2(clip) / clip.w;
		const glm::vec2 anchor = glm::vec2(viewport.Min.x, viewport.Min.y) + (ndc + 1.0f) * half_viewport;
		const ImVec2 anchor_pos(anchor.x, anchor.y);
		if (!viewport.Contains(anchor_pos))
			return;

		const char* axis_labels[] = {"X", "Y", "Z"};
		const ImU32 axis_colors[] = {IM_COL32(251, 122, 116, 255), IM_COL32(142, 224, 152, 255),
		                            IM_COL32(112, 181, 255, 255)};
		const glm::vec2 edge_on_directions[] = {{1.0f, 0.0f}, {0.0f, -1.0f}, {0.6f, 0.8f}};
		const ImU32 shadow = IM_COL32(22, 20, 22, 235);
		const float handle_radius = 10.0f;
		auto* draw = ImGui::GetWindowDrawList();
		draw->PushClipRect(viewport.Min, viewport.Max, true);
		ImGui::PushID("voxel_grid_axes");
		for (int axis = 0; axis < 3; ++axis)
		{
			const glm::vec4 clip_axis = view_projection[axis];
			// Differentiate the perspective projection along the world axis at the grid center.
			const glm::vec2 pixels = (glm::vec2(clip_axis) - ndc * clip_axis.w) * (half_viewport / clip.w);
			const float speed = glm::length(pixels);
			if (!std::isfinite(speed))
				continue;

			const bool edge_on = speed * grid.cell_size < 0.25f;
			const glm::vec2 direction = edge_on ? edge_on_directions[axis] : pixels / speed;
			const float world_step = edge_on ? grid.cell_size / 24.0f : 1.0f / speed;
			const glm::vec2 arm = direction * (44.0f + 22.0f * axis);
			ImVec2 tip(anchor.x + arm.x, anchor.y + arm.y);
			if (!viewport.Contains(tip))
				tip = ImVec2(anchor.x - arm.x, anchor.y - arm.y);

			const ImGuiID id = ImGui::GetID(axis_labels[axis]);
			ImRect hit(ImVec2(tip.x - handle_radius, tip.y - handle_radius),
			           ImVec2(tip.x + handle_radius, tip.y + handle_radius));
			hit.ClipWith(viewport);
			bool hovered = false;
			bool held = false;
			if (voxel_gizmo_drag.id == 0 && scene_viewport_hovered && !hit.IsInverted() &&
			    ImGui::ItemAdd(hit, id, nullptr, ImGuiItemFlags_NoNav))
			{
				ImGui::ButtonBehavior(hit, id, &hovered, &held, ImGuiButtonFlags_MouseButtonLeft);
			}
			if (held)
			{
				const ImVec2 mouse = ImGui::GetMousePos();
				auto& drag = voxel_gizmo_drag;
				drag = {id, axis, {mouse.x, mouse.y}, direction * world_step, grid};
				if (voxel_gizmo_mode == Voxel_Gizmo_Mode::Cell_Count)
				{
					const uint64_t other_cells = grid.Get_Size() / grid.dimensions[axis];
					drag.max_cell_count = static_cast<uint32_t>(
					    std::clamp(Max_Voxel_Cells() / other_cells, uint64_t(1), uint64_t(4096)));
				}
			}

			const bool active = voxel_gizmo_drag.id == id;
			const ImU32 color = active || hovered ? IM_COL32(255, 239, 227, 255) : axis_colors[axis];
			draw->AddLine(anchor_pos, tip, shadow, 5.0f);
			draw->AddLine(anchor_pos, tip, color, 2.0f);
			draw->AddCircleFilled(tip, handle_radius, shadow);
			draw->AddCircle(tip, handle_radius, color, 0, 1.5f);
			const ImVec2 label_size = ImGui::CalcTextSize(axis_labels[axis]);
			draw->AddText(ImVec2(tip.x - label_size.x * 0.5f, tip.y - label_size.y * 0.5f), color, axis_labels[axis]);
			if (active || hovered)
			{
				ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeAll);
				switch (voxel_gizmo_mode)
				{
					case Voxel_Gizmo_Mode::Move:
						ImGui::SetTooltip("Move %s   %.3f", axis_labels[axis], grid.origin[axis]);
						break;
					case Voxel_Gizmo_Mode::Cell_Size:
						ImGui::SetTooltip("Uniform cell size   %.4f", grid.cell_size);
						break;
					case Voxel_Gizmo_Mode::Cell_Count:
						ImGui::SetTooltip("%s cells   %u", axis_labels[axis], grid.dimensions[axis]);
						break;
				}
			}
		}
		ImGui::PopID();
		draw->PopClipRect();
	}

	void Render_Scene_Viewport()
	{
		scene_viewport_valid   = false;
		scene_viewport_hovered = false;

		engine::Image_View *scene_image = nullptr;
		if (render_graph && render_graph->resources_manager)
		{
			scene_image = render_graph->resources_manager->Get_Image_View_From_Name("bf");
		}

		if (!scene_image || !scene_image->image_metadata)
		{
			const ImVec2 available = ImGui::GetContentRegionAvail();
			const char  *message   = "Viewport image 'bf' is unavailable";
			const ImVec2 text_size  = ImGui::CalcTextSize(message);
			ImGui::SetCursorPos(ImVec2(
			    std::max(0.0f, (available.x - text_size.x) * 0.5f),
			    std::max(0.0f, (available.y - text_size.y) * 0.5f)));
			ImGui::TextDisabled("%s", message);
			return;
		}

		Add_Image("bf", scene_image);
		const bool has_voxel_gizmo = cfd_renderer && cluster_renderer;
		if (has_voxel_gizmo)
		{
			Render_Voxel_Gizmo_Toolbar();
			ImGui::Separator();
		}

		const ImVec2     available   = ImGui::GetContentRegionAvail();
		const glm::uvec2 image_extent = scene_image->image_metadata->Get_Image_Size();
		if (available.x <= 1.0f || available.y <= 1.0f || image_extent.x == 0 || image_extent.y == 0)
		{
			return;
		}

		const float scale = std::min(
		    available.x / static_cast<float>(image_extent.x),
		    available.y / static_cast<float>(image_extent.y));
		const ImVec2 image_size(
		    static_cast<float>(image_extent.x) * scale,
		    static_cast<float>(image_extent.y) * scale);
		const ImVec2 cursor = ImGui::GetCursorPos();
		ImGui::SetCursorPos(ImVec2(
		    cursor.x + (available.x - image_size.x) * 0.5f,
		    cursor.y + (available.y - image_size.y) * 0.5f));

		ImGui::Image(
		    (ImTextureID) dsets_arrays->Get_Dset_By_Name("bf"), image_size,
		    ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

		scene_viewport_min     = ImGui::GetItemRectMin();
		scene_viewport_max     = ImGui::GetItemRectMax();
		scene_viewport_valid   = true;
		scene_viewport_hovered = ImGui::IsItemHovered();

		const float wheel_delta = ImGui::GetIO().MouseWheel;
		if (scene_viewport_hovered && wheel_delta != 0.0f)
		{
			if (cluster_renderer)
			{
				cluster_renderer->camera.Adjust_Movement_Speed(wheel_delta);
			}
			if (gs_renderer)
			{
				gs_renderer->camera.Adjust_Movement_Speed(wheel_delta);
			}
		}

		ImGui::GetWindowDrawList()->AddRect(scene_viewport_min, scene_viewport_max, ImGui::GetColorU32(ImGuiCol_Border));
		if (has_voxel_gizmo && voxel_gizmo_visible)
		{
			Render_Voxel_Gizmo();
			Update_Voxel_Gizmo_Drag();
		}
	}

	void Render_Debugger_Window()
	{
		const ImGuiViewport *main_viewport = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(main_viewport->WorkPos, ImGuiCond_Always);
		ImGui::SetNextWindowSize(main_viewport->WorkSize, ImGuiCond_Always);
		ImGui::SetNextWindowViewport(main_viewport->ID);

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		const ImGuiWindowFlags root_flags =
		    ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
		    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoNavFocus |
		    ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

		ImGui::Begin("CodeVK Engine Workspace", nullptr, root_flags);
		ImGui::PopStyleVar();
		Render_Application_Header();

		const ImGuiID dockspace_id = ImGui::GetID("CodeVK Workspace Dockspace");
		if (!ImGui::DockBuilderGetNode(dockspace_id))
		{
			ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
			ImGui::DockBuilderSetNodeSize(dockspace_id, ImGui::GetContentRegionAvail());
			ImGuiID viewport_dock = 0;
			ImGuiID tools_dock = 0;
			ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Right, 0.36f,
			                            &tools_dock, &viewport_dock);
			ImGui::DockBuilderDockWindow("Scene viewport", viewport_dock);
			for (Debugger_Page page : debugger_pages)
			{
				if (Is_Debugger_Page_Available(page))
					ImGui::DockBuilderDockWindow(Get_Debugger_Page_Title(page), tools_dock);
			}
			ImGui::DockBuilderFinish(dockspace_id);
		}
		ImGui::DockSpace(dockspace_id);
		ImGui::End();

		// Hidden or inactive viewport tabs must not retain the previous frame's brush target.
		scene_viewport_valid = false;
		scene_viewport_hovered = false;
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::GetStyleColorVec4(ImGuiCol_ChildBg));
		if (ImGui::Begin("Scene viewport", nullptr,
		                 ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
		{
			Render_Scene_Viewport();
		}
		ImGui::End();
		ImGui::PopStyleColor();
		if (!scene_viewport_valid || !voxel_gizmo_visible)
			voxel_gizmo_drag.id = 0;

		ImGuiID fluid_dock_id = 0;
		for (Debugger_Page page : debugger_pages)
		{
			if (!Is_Debugger_Page_Available(page))
				continue;
			// Add the new tab beside Fluid simulation in workspaces with saved docking layouts.
			if (page == Debugger_Page::Voxel_Grid && fluid_dock_id != 0)
				ImGui::SetNextWindowDockID(fluid_dock_id, ImGuiCond_FirstUseEver);
			const bool visible = ImGui::Begin(Get_Debugger_Page_Title(page), nullptr, ImGuiWindowFlags_HorizontalScrollbar);
			if (page == Debugger_Page::Fluid_Simulation)
				fluid_dock_id = ImGui::GetWindowDockID();
			if (visible)
				Render_Debugger_Page(page);
			ImGui::End();
		}
	}
	void Render_Graph_Profiler()
	{
		profilers_window.cpuGraph.LoadFrameData(Profiler::Get_Instance()->cpu_tasks.data(),
		                                       Profiler::Get_Instance()->cpu_tasks.size());
		profilers_window.gpuGraph.LoadFrameData(Profiler::Get_Instance()->gpu_tasks.data(),
		                                       Profiler::Get_Instance()->gpu_tasks.size());
		profilers_window.RenderContent();
	}

	void Add_Smoke_Pretty(CodeCuda::CodeCudaContext *context, const glm::vec2 mouse_position)
	{
		if (!context || CodeCuda::FluidSimulation::s_width <= 0 || CodeCuda::FluidSimulation::s_height <= 0)
		{
			return;
		}

		auto random_pretty_color = [this]() {
			float base_hue        = 0.0f;
			float base_saturation = 0.0f;
			float base_value      = 0.0f;
			ImGui::ColorConvertRGBtoHSV(pretty_smoke_base_color[0], pretty_smoke_base_color[1],
			                            pretty_smoke_base_color[2], base_hue, base_saturation, base_value);

			float hue = base_hue + glm::linearRand(-pretty_smoke_color_spread, pretty_smoke_color_spread);
			hue -= glm::floor(hue);
			const float saturation = glm::clamp(base_saturation * glm::linearRand(0.82f, 1.12f), 0.0f, 1.0f);
			const float value      = glm::clamp(base_value * glm::linearRand(0.82f, 1.12f), 0.0f, 1.0f);

			glm::vec4 color(0.0f, 0.0f, 0.0f,
			                glm::clamp(pretty_smoke_opacity * glm::linearRand(0.82f, 1.08f), 0.0f, 1.0f));
			ImGui::ColorConvertHSVtoRGB(hue, saturation, value, color.r, color.g, color.b);
			return color;
		};

		const int max_simulation_dimension =
		    std::max(CodeCuda::FluidSimulation::s_width, CodeCuda::FluidSimulation::s_height);
		const int radius = std::clamp(pretty_smoke_brush_radius, 1, max_simulation_dimension);
		if (!pretty_smoke_stroke_active)
		{
			pretty_smoke_last_mouse_position = mouse_position;
			pretty_smoke_last_color         = random_pretty_color();
			pretty_smoke_stroke_active      = true;
		}

		const glm::vec2 mouse_delta      = mouse_position - pretty_smoke_last_mouse_position;
		const float     distance        = glm::length(mouse_delta);
		const float     spacing_scale    = glm::mix(1.0f, 0.12f, pretty_smoke_trail_smoothness);
		const float     sample_spacing   = std::max(1.0f, static_cast<float>(radius) * spacing_scale);
		const int       sample_count     = std::max(1, static_cast<int>(glm::ceil(distance / sample_spacing)));
		const glm::vec4 new_color        = random_pretty_color();
		const glm::vec2 stroke_direction = distance > 0.001f ? mouse_delta / distance : glm::vec2(0.0f);
		const glm::vec2 stroke_normal(-stroke_direction.y, stroke_direction.x);
		const float     coordinate_scale =
		    1023.0f / static_cast<float>(std::max(1, max_simulation_dimension));

		for (int sample = 1; sample <= sample_count; ++sample)
		{
			const float t      = static_cast<float>(sample) / static_cast<float>(sample_count);
			const float jitter = glm::linearRand(-1.0f, 1.0f) * pretty_smoke_turbulence *
			                     static_cast<float>(radius) * coordinate_scale;
			const glm::vec2 interpolated_position =
			    glm::mix(pretty_smoke_last_mouse_position, mouse_position, t) + stroke_normal * jitter;
			const float     smooth_t = t * t * (3.0f - 2.0f * t);
			const glm::vec4 interpolated_color =
			    glm::mix(pretty_smoke_last_color, new_color, smooth_t);

			const float u = glm::clamp(interpolated_position.x / 1023.0f, 0.0f, 1.0f);
			const float v = glm::clamp(interpolated_position.y / 1023.0f, 0.0f, 1.0f);
			const int   x = static_cast<int>(u * static_cast<float>(CodeCuda::FluidSimulation::s_width - 1));
			const int   y = static_cast<int>((1.0f - v) * static_cast<float>(CodeCuda::FluidSimulation::s_height - 1));

			const glm::vec2 simulation_delta(
			    mouse_delta.x * static_cast<float>(CodeCuda::FluidSimulation::s_width) /
			        (1023.0f * static_cast<float>(sample_count)),
			    mouse_delta.y * static_cast<float>(CodeCuda::FluidSimulation::s_height) /
			        (1023.0f * static_cast<float>(sample_count)));
			const glm::vec2 curl_velocity(-simulation_delta.y, simulation_delta.x);
			const glm::vec2 velocity =
			    simulation_delta * pretty_smoke_flow_strength +
			    curl_velocity * (glm::linearRand(-1.0f, 1.0f) * pretty_smoke_turbulence *
			                    pretty_smoke_flow_strength);

			CodeCuda::FluidSimulation::C_AddVelocityGPU(x, y, radius,
			                                            velocity.x, -velocity.y, context);
			CodeCuda::FluidSimulation::C_AddSmokeGPU(x, y, radius,
			                                         interpolated_color.r, interpolated_color.g,
			                                         interpolated_color.b, interpolated_color.a, context);
		}

		pretty_smoke_last_mouse_position = mouse_position;
		pretty_smoke_last_color         = new_color;
	}

	void Lattice_Info()
	{
		if (!imgui_renderer_ui::Section_Header("Lattice###fluid_lattice", ImGuiTreeNodeFlags_DefaultOpen))
			return;
		if (!cfd_renderer)
		{
			ImGui::TextDisabled("CFD renderer is unavailable.");
			return;
		}

		Pc_Voxel_Grid& lattice_config = cfd_renderer->voxel_grid.pc_voxel_grid;
		if (!lattice_config_initialized)
		{
			lattice_config_initialized = true;
		}
		if (ImGui::BeginTable("##fluid_lattice_properties", 2,
		                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
		{
			bool has_changed = false;
			ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
			ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
			auto property = [](const char* label) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::AlignTextToFramePadding();
				ImGui::TextUnformatted(label);
				ImGui::TableSetColumnIndex(1);
				ImGui::SetNextItemWidth(-1.0f);
			};
			property("Origin (X, Y, Z)");
			imgui_renderer_ui::Drag_Position("##lattice_origin", lattice_config.origin);
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("Minimum corner in the mesh coordinate space.");

			int dimensions[3] = {int(lattice_config.dimensions.x), int(lattice_config.dimensions.y),
			                     int(lattice_config.dimensions.z)};
			property("Cells (X, Y, Z)");
			if (ImGui::DragInt3("##lattice_dimensions", dimensions, 1.0f, 1, 4096, "%d",
			                    ImGuiSliderFlags_AlwaysClamp))
			{
				Set_Voxel_Grid_Dimensions(glm::uvec3(dimensions[0], dimensions[1], dimensions[2]));
			}
			property("Cell size");
			imgui_renderer_ui::Drag_Logarithmic_Float("##lattice_cell_size",
			    &lattice_config.cell_size, 0.0001f, 10000.0f, "%.4f");
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("Edge length of each cubic cell, in mesh units.");
			ImGui::EndTable();
		}

		const glm::vec3 extent = glm::vec3(lattice_config.dimensions) * lattice_config.cell_size;
		const glm::vec3 maximum = lattice_config.origin + extent;
		const uint64_t cells = lattice_config.Get_Size();
		ImGui::TextDisabled("Extent: %.3f x %.3f x %.3f", extent.x, extent.y, extent.z);
		ImGui::TextDisabled("Maximum corner: %.3f, %.3f, %.3f", maximum.x, maximum.y, maximum.z);
		ImGui::TextDisabled("%llu cells", static_cast<unsigned long long>(cells));
		if (!lattice_config.Is_Valid())
		{
			ImGui::TextWrapped("Enter finite coordinates, positive cell size, and dimensions from 1 to 4096.");
			return;
		}

		ImGui::TextDisabled("Lattice preview");
		ImGui::SetItemTooltip("Grid lines are sampled for readability.");
		const ImVec2 canvas_min = ImGui::GetCursorScreenPos();
		const ImVec2 canvas_size(std::max(1.0f, ImGui::GetContentRegionAvail().x), 220.0f);
		ImGui::InvisibleButton("##lattice_preview", canvas_size);
		auto* draw = ImGui::GetWindowDrawList();
		const ImVec2 canvas_max(canvas_min.x + canvas_size.x, canvas_min.y + canvas_size.y);
		draw->AddRectFilled(canvas_min, canvas_max, ImGui::GetColorU32(ImGuiCol_ChildBg));
		draw->AddRect(canvas_min, canvas_max, ImGui::GetColorU32(ImGuiCol_Border));
		draw->PushClipRect(canvas_min, canvas_max, true);
		const float projected_width = 0.866f * (extent.x + extent.z);
		const float projected_height = 0.5f * (extent.x + extent.z) + extent.y;
		const float scale = std::min(std::max(1.0f, canvas_size.x - 32.0f) / projected_width,
		                             (canvas_size.y - 32.0f) / projected_height);
		auto project = [&](glm::vec3 point) {
			point -= extent * 0.5f;
			return ImVec2(canvas_min.x + canvas_size.x * 0.5f + (point.x - point.z) * 0.866f * scale,
			              canvas_min.y + canvas_size.y * 0.5f + ((point.x + point.z) * 0.5f - point.y) * scale);
		};
		const ImU32 grid_color = ImGui::GetColorU32(ImGuiCol_TextDisabled, 0.45f);
		const ImU32 edge_color = ImGui::GetColorU32(imgui_renderer_ui::Accent_Color());
		for (int axis = 0; axis < 3; ++axis)
		{
			const int next = (axis + 1) % 3;
			const int last = (axis + 2) % 3;
			const uint32_t step = std::max(1u, (lattice_config.dimensions[axis] + 23u) / 24u);
			for (uint32_t cell = step; cell < lattice_config.dimensions[axis]; cell += step)
			{
				glm::vec3 start(0.0f), end(0.0f);
				start[axis] = end[axis] = float(cell) * lattice_config.cell_size;
				end[next] = extent[next];
				draw->AddLine(project(start), project(end), grid_color);
				end[next] = 0.0f;
				end[last] = extent[last];
				draw->AddLine(project(start), project(end), grid_color);
			}
			for (int corner = 0; corner < 4; ++corner)
			{
				glm::vec3 start(0.0f);
				start[next] = (corner & 1) ? extent[next] : 0.0f;
				start[last] = (corner & 2) ? extent[last] : 0.0f;
				glm::vec3 end = start;
				end[axis] = extent[axis];
				draw->AddLine(project(start), project(end), edge_color, 1.5f);
			}
		}
		const int slice_axis = lattice_config.plane_selected == glm::uvec3(1, 0, 1) ? 1 :
		                       (lattice_config.plane_selected == glm::uvec3(0, 1, 1) ? 0 : 2);
		const uint32_t slice = std::min(lattice_config.selected_dimension_offset,
		                                lattice_config.dimensions[slice_axis] - 1);
		const int next = (slice_axis + 1) % 3;
		const int last = (slice_axis + 2) % 3;
		ImVec2 slice_corners[4];
		for (int corner = 0; corner < 4; ++corner)
		{
			glm::vec3 point(0.0f);
			// Show the selected voxel layer at its cell center, in clockwise order.
			point[slice_axis] = (static_cast<float>(slice) + 0.5f) * lattice_config.cell_size;
			point[next] = (corner == 2 || corner == 3) ? extent[next] : 0.0f;
			point[last] = (corner == 1 || corner == 2) ? extent[last] : 0.0f;
			slice_corners[corner] = project(point);
		}
		const ImVec4 slice_color = imgui_renderer_ui::Accent_Color();
		draw->AddQuadFilled(slice_corners[0], slice_corners[1], slice_corners[2], slice_corners[3],
		                    ImGui::GetColorU32(imgui_renderer_ui::With_Alpha(slice_color, 0.24f)));
		draw->AddQuad(slice_corners[0], slice_corners[1], slice_corners[2], slice_corners[3],
		              ImGui::GetColorU32(slice_color), 2.5f);
		draw->PopClipRect();
		ImGui::TextDisabled("Selected slice: %s plane, %s = %u (0-%u)",
		                    slice_axis == 0 ? "YZ" : (slice_axis == 1 ? "XZ" : "XY"),
		                    slice_axis == 0 ? "X" : (slice_axis == 1 ? "Y" : "Z"),
		                    slice, lattice_config.dimensions[slice_axis] - 1);
		ImGui::Spacing();
	}

	void Voxel_Projection_Info()
	{
		if (!imgui_renderer_ui::Section_Header("Slice projection###fluid_voxel_projection", ImGuiTreeNodeFlags_DefaultOpen))
			return;

		Pc_Voxel_Grid& lattice_config = cfd_renderer->voxel_grid.pc_voxel_grid;
		const glm::uvec3 planes[] = {glm::uvec3(1, 1, 0), glm::uvec3(1, 0, 1), glm::uvec3(0, 1, 1)};
		int plane = lattice_config.plane_selected == planes[1] ? 1 :
		            (lattice_config.plane_selected == planes[2] ? 2 : 0);
		if (ImGui::BeginTable("##fluid_voxel_projection_properties", 2,
		                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
		{
			ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
			ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
			auto property = [](const char* label) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::AlignTextToFramePadding();
				ImGui::TextUnformatted(label);
				ImGui::TableSetColumnIndex(1);
				ImGui::SetNextItemWidth(-1.0f);
			};

			property("Plane");
			if (ImGui::Combo("##voxel_projection_plane", &plane, "XY (slice Z)\0XZ (slice Y)\0YZ (slice X)\0"))
			{
				lattice_config.plane_selected = planes[plane];
			}

			const int slice_axis = 2 - plane;
			const int max_slice = std::max(0, static_cast<int>(lattice_config.dimensions[slice_axis]) - 1);
			int slice = static_cast<int>(std::min(lattice_config.selected_dimension_offset,
			                                     static_cast<uint32_t>(max_slice)));
			property("Slice index");
			ImGui::SliderInt("##voxel_projection_slice", &slice, 0, max_slice, "%d",
			                 ImGuiSliderFlags_AlwaysClamp);
			lattice_config.selected_dimension_offset = static_cast<uint32_t>(slice);
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("Zero-based cell index along the %s axis.", slice_axis == 0 ? "X" : (slice_axis == 1 ? "Y" : "Z"));

			ImGui::EndTable();
		}

		if (!lattice_config.Is_Valid())
			return;

		const char* projection_name = "slice_projection";
		auto* projection = render_graph->resources_manager->Get_Image_View_From_Name(projection_name);
		if (!projection || !projection->image_metadata)
		{
			ImGui::TextDisabled("Slice projection is unavailable.");
			return;
		}

		const glm::uvec3& dimensions = lattice_config.dimensions;
		const float width = static_cast<float>(dimensions[plane == 2 ? 2 : 0]);
		const float height = static_cast<float>(dimensions[plane == 1 ? 2 : 1]);
		const ImVec2 available = ImGui::GetContentRegionAvail();
		if (available.x <= 0.0f)
			return;

		// Leave room for the Lattice header below the preview.
		const float max_height = std::clamp(
		    available.y - ImGui::GetFrameHeightWithSpacing() - ImGui::GetStyle().ItemSpacing.y,
		    120.0f, 320.0f);
		const float scale = std::min(available.x / width, max_height / height);
		const ImVec2 image_size(width * scale, height * scale);
		Add_Image(projection_name, projection);
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (available.x - image_size.x) * 0.5f);
		ImGui::Image((ImTextureID) dsets_arrays->Get_Dset_By_Name(projection_name), image_size);
		ImGui::Spacing();
	}

	void Fluid_Sim_Info()
	{
		CodeCuda::FluidSimulation::sim_params fluid_sim_params{};
		if (CodeCuda::FluidSimulation::C_GetSimulationParams(&fluid_sim_params) != CodeCuda::C_Res::OK)
		{
			ImGui::TextDisabled("Unable to read fluid simulation parameters.");
			return;
		}

		bool        params_changed        = false;
		static bool simulation_action_fail = false;
		auto        run_simulation_action  = [](CodeCuda::C_Res result) {
            simulation_action_fail = result != CodeCuda::C_Res::OK;
		};

		ImGui::TextDisabled("Grid: %d x %d", CodeCuda::FluidSimulation::s_width, CodeCuda::FluidSimulation::s_height);
		const float quick_control_width =
		    (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
		if (ImGui::Button("Restart simulation", ImVec2(quick_control_width, 30.0f)))
		{
			run_simulation_action(CodeCuda::FluidSimulation::C_RestartSimulation());
		}
		ImGui::SameLine();
		params_changed |= ImGui::Checkbox("GPU simulation", &fluid_sim_params.gpu_sim);

		std::string resources_path =
		    systems::Os::Get_Instance()->Get_Engine_Resources_Path() + "\\Images";

		static std::vector<std::string> image_paths;
		static std::string              selected_image_path;
		static char                     search_buffer[128] = {};
		static bool                     images_scanned     = false;
		static bool                     image_load_failed   = false;
		static std::vector<std::string> sequence_folder_paths;
		static std::string              selected_sequence_folder_path;
		static int                      sequence_frame_spacing = 1;
		static bool                     sequence_folders_scanned = false;
		static bool                     sequence_load_failed     = false;

		auto scan_sequence_folders = [&]() {
			sequence_folder_paths.clear();
			const std::filesystem::path engine_resources_path =
			    systems::Os::Get_Instance()->Get_Assets_Path() + "\\Animations";
			std::error_code scan_error;
			for (std::filesystem::recursive_directory_iterator iterator(engine_resources_path, scan_error), end;
			     iterator != end && !scan_error;
			     iterator.increment(scan_error))
			{
				if (!iterator->is_directory())
				{
					continue;
				}

				bool contains_images = false;
				std::error_code folder_error;
				for (const auto &entry : std::filesystem::directory_iterator(iterator->path(), folder_error))
				{
					if (folder_error)
					{
						break;
					}
					if (!entry.is_regular_file())
					{
						continue;
					}
					std::string extension = entry.path().extension().string();
					std::transform(extension.begin(), extension.end(), extension.begin(),
					               [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
					contains_images = extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
					                 extension == ".bmp" || extension == ".tga";
					if (contains_images)
					{
						break;
					}
				}
				if (contains_images)
				{
					sequence_folder_paths.emplace_back(iterator->path().string());
				}
			}
			std::sort(sequence_folder_paths.begin(), sequence_folder_paths.end());
			sequence_folders_scanned = true;
		};

		if (!images_scanned)
		{
			std::error_code scan_error;
			if (std::filesystem::exists(resources_path, scan_error))
			{
				for (const auto &dir : std::filesystem::directory_iterator(resources_path, scan_error))
				{
					if (scan_error)
					{
						break;
					}
					if (dir.is_regular_file())
					{
						image_paths.emplace_back(dir.path().string());
					}
				}
			}
			std::sort(image_paths.begin(), image_paths.end());
			images_scanned = true;
		}
		if (!sequence_folders_scanned)
		{
			scan_sequence_folders();
		}

		if (imgui_renderer_ui::Section_Header("Image import###fluid_image_import"))
		{
			ImGui::TextDisabled("Load an image as smoke density or a solid mask.");

			ImGui::SetNextItemWidth(-1.0f);
			ImGui::InputTextWithHint(
			    "##ImageSearch",
			    "Search images...",
			    search_buffer,
			    sizeof(search_buffer));

			ImGui::Spacing();

			const float section_height = 260.0f;

			if (ImGui::BeginChild(
			        "##ImagesSection",
			        ImVec2(0.0f, section_height),
			        ImGuiChildFlags_Borders,
			        ImGuiWindowFlags_AlwaysVerticalScrollbar))
			{
				for (int i = 0; i < static_cast<int>(image_paths.size()); ++i)
				{
					const std::string &path = image_paths[i];

					const std::string filename =
					    std::filesystem::path(path).filename().string();

					if (search_buffer[0] != '\0')
					{
						if (filename.find(search_buffer) == std::string::npos)
							continue;
					}

					ImGui::PushID(i);

					const bool selected = selected_image_path == path;

					const float row_height = 32.0f;

					if (ImGui::Selectable(
					        "##ImageRow",
					        selected,
					        ImGuiSelectableFlags_AllowOverlap,
					        ImVec2(0.0f, row_height)))
					{
						selected_image_path = path;
					}

					ImGui::SameLine();

					const ImVec2 row_min = ImGui::GetItemRectMin();

					ImGui::SetCursorScreenPos(
					    ImVec2(
					        row_min.x + 8.0f,
					        row_min.y + 7.0f));

					ImGui::TextUnformatted(filename.c_str());

					if (ImGui::IsItemHovered())
					{
						ImGui::SetTooltip("%s", path.c_str());
					}

					const float button_width = 60.0f;

					ImGui::SetCursorScreenPos(
					    ImVec2(
					        ImGui::GetWindowPos().x +
					            ImGui::GetWindowContentRegionMax().x -
					            button_width - 8.0f,

					        row_min.y + 4.0f));

					if (ImGui::Button("Load", ImVec2(button_width, 24.0f)))
					{
						selected_image_path = path;

						stbi_uc *pixels_data = stbi_load(selected_image_path.c_str(), &width, &height, &channels, STBI_rgb_alpha);
						image_load_failed     = pixels_data == nullptr;
						if (!pixels_data)
						{
							image_pixels.clear();
							solid_mask.clear();
						}
						else
						{
							image_pixels.resize(static_cast<size_t>(width) * height);
							solid_mask.resize(static_cast<size_t>(width) * height);
							for (int y = 0; y < height; ++y)
							{
								for (int x = 0; x < width; ++x)
								{
									const size_t pixel_index = static_cast<size_t>(height - 1 - y) * width + x;
									const size_t byte_index  = pixel_index * 4;

									image_pixels[static_cast<size_t>(y) * width + x] = glm::vec4(
									    static_cast<float>(pixels_data[byte_index + 0]) / 255.0f,
									    static_cast<float>(pixels_data[byte_index + 1]) / 255.0f,
									    static_cast<float>(pixels_data[byte_index + 2]) / 255.0f,
									    static_cast<float>(pixels_data[byte_index + 3]) / 255.0f);

									solid_mask[static_cast<size_t>(y) * width + x] =
									    image_pixels[static_cast<size_t>(y) * width + x].w > 0.5f ? 1 : 0;
								}
							}
							stbi_image_free(pixels_data);
						}
					}

					ImGui::PopID();
				}
			}

			ImGui::EndChild();

			if (!selected_image_path.empty())
			{
				ImGui::Spacing();
				ImGui::TextDisabled("Selected:");
				ImGui::SameLine();
				ImGui::TextUnformatted(
				    std::filesystem::path(selected_image_path)
				        .filename()
				        .string()
				        .c_str());
			}
			if (image_load_failed)
			{
				ImGui::TextColored(ImVec4(0.95f, 0.38f, 0.42f, 1.0f), "The selected image could not be loaded.");
			}

			if (!image_pixels.empty())
			{
				if (ImGui::Button("Load Image as Smoke"))
				{
					run_simulation_action(CodeCuda::FluidSimulation::C_MapImageToSmoke(width, height, 4,
					                                                                 image_pixels.data()));
				}
			}
			if (!solid_mask.empty())
			{
				ImGui::SameLine();
				if (ImGui::Button("Use Solid Mask"))
				{
					run_simulation_action(CodeCuda::FluidSimulation::C_MapSolidMask(width, height,
					                                                              solid_mask.data()));
				}
			}

			ImGui::SeparatorText("Color frame sequence");
			ImGui::TextDisabled("Load a folder of color frames from the animation assets path.");
			if (ImGui::Button("Refresh folders"))
			{
				scan_sequence_folders();
			}

			if (ImGui::BeginChild(
			        "##ColorSequenceFolders",
			        ImVec2(0.0f, 180.0f),
			        ImGuiChildFlags_Borders,
			        ImGuiWindowFlags_AlwaysVerticalScrollbar))
			{
				const std::filesystem::path animations_path =
				    systems::Os::Get_Instance()->Get_Assets_Path() + "\\Animations";
				for (int i = 0; i < static_cast<int>(sequence_folder_paths.size()); ++i)
				{
					const std::string &folder_path = sequence_folder_paths[i];
					std::error_code relative_path_error;
					const std::string folder_label =
					    std::filesystem::relative(folder_path, animations_path, relative_path_error).string();

					ImGui::PushID(i);
					const bool selected = selected_sequence_folder_path == folder_path;
					if (ImGui::Selectable(folder_label.c_str(), selected, ImGuiSelectableFlags_AllowOverlap,
					                      ImVec2(0.0f, 32.0f)))
					{
						selected_sequence_folder_path = folder_path;
					}

					const ImVec2 row_min      = ImGui::GetItemRectMin();
					const float  button_width = 60.0f;
					ImGui::SetCursorScreenPos(ImVec2(
					    ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x - button_width - 8.0f,
					    row_min.y + 4.0f));
					if (ImGui::Button("Load", ImVec2(button_width, 24.0f)))
					{
						selected_sequence_folder_path = folder_path;
						color_animator.Load_Frames_Cpu(selected_sequence_folder_path, true);
						color_animator.frame_spacing = sequence_frame_spacing;
						color_animator.stop         = true;
						sequence_load_failed = color_animator.images_frames_cpu.empty();
					}
					ImGui::PopID();
				}
			}
			ImGui::EndChild();

			if (sequence_load_failed)
			{
				ImGui::TextColored(ImVec4(0.95f, 0.38f, 0.42f, 1.0f),
				                   "No loadable, consistently sized frames were found in that folder.");
			}

			const bool sequence_loaded = !color_animator.images_frames_cpu.empty();
			if (sequence_loaded)
			{
				ImGui::Text("Frames: %d | Size: %u x %u | Current: %d",
				            color_animator.animation_info.frame_count,
				            color_animator.animation_info.sprite_size_px.x,
				            color_animator.animation_info.sprite_size_px.y,
				            color_animator.animation_info.current_frame + 1);
			}
			ImGui::SliderInt("Frame spacing##ColorSequence", &sequence_frame_spacing, 1, 120,
		                     "%d", ImGuiSliderFlags_Logarithmic);
			color_animator.frame_spacing = sequence_frame_spacing;

			if (!sequence_loaded)
			{
				ImGui::BeginDisabled();
			}
			if (ImGui::Button("Play##ColorSequence"))
			{
				color_animator.stop = false;
			}
			ImGui::SameLine();
			if (ImGui::Button("Stop##ColorSequence"))
			{
				color_animator.stop = true;
			}
			ImGui::SameLine();
			if (ImGui::Button("Clear##ColorSequence"))
			{
				color_animator.Clear_Cpu();
				sequence_load_failed = false;
			}
			if (!sequence_loaded)
			{
				ImGui::EndDisabled();
			}

		}

		static int random_velocity_scale = 10;

		ImGui::SeparatorText("Viewport Tool");
		static int   fluid_tool                        = 0;
		static int   fluid_brush_radius                 = 25;
		static float fluid_smoke_color[4]               = {0.15f, 0.05f, 0.25f, 1.0f};
		static float fluid_velocity_strength            = 0.2f;
		static float fluid_radial_velocity_strength      = 1.0f;
		static float fluid_pressure_strength            = 1.0f;
		static float fluid_emitter_velocity_direction[2] = {1.0f, 0.0f};
		static float fluid_emitter_color[4]             = {0.15f, 0.05f, 0.25f, 1.0f};
		static bool  fluid_tool_enabled                 = true;

		const char *fluid_tools[]            = {"Smoke", "Velocity", "Add solid", "Erase solid",
		                                       "Radial velocity", "Add emitter", "Pretty smoke", "Pressure"};
		const char *fluid_tool_descriptions[] = {
		    "Paint smoke with the selected color.",
		    "Drag to push the fluid in the cursor direction.",
		    "Paint solid obstacles into the simulation.",
		    "Remove solid obstacles from the simulation.",
		    "Push fluid outward from the cursor.",
		    "Place a persistent smoke and velocity source.",
		    "Paint a smooth, colorful trail that responds to your stroke.",
		    "Add signed pressure inside the brush area."};

		const int max_simulation_dimension =
		    CodeCuda::FluidSimulation::s_width > CodeCuda::FluidSimulation::s_height ? CodeCuda::FluidSimulation::s_width : CodeCuda::FluidSimulation::s_height;
		const int max_brush_radius = max_simulation_dimension > 0 ? max_simulation_dimension : 1;

		if (ImGui::BeginCombo("Tool", fluid_tools[fluid_tool]))
		{
			for (int tool_index = 0; tool_index < IM_ARRAYSIZE(fluid_tools); ++tool_index)
			{
				const bool selected = fluid_tool == tool_index;
				if (ImGui::Selectable(fluid_tools[tool_index], selected) && !selected)
				{
					pretty_smoke_stroke_active = false;
					fluid_tool = tool_index;
				}
				ImGui::SetItemTooltip("%s", fluid_tool_descriptions[tool_index]);
				if (selected)
					ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}
		else
		{
			ImGui::SetItemTooltip("%s", fluid_tool_descriptions[fluid_tool]);
		}

		if (ImGui::BeginTable("##fluid_tool_properties", 2,
		                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
		{
			ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
			ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
			auto begin_property = [](const char *label) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::AlignTextToFramePadding();
				ImGui::TextUnformatted(label);
				ImGui::TableSetColumnIndex(1);
				ImGui::SetNextItemWidth(-1.0f);
			};

			begin_property("Enabled");
			ImGui::Checkbox("##fluid_tool_enabled", &fluid_tool_enabled);
			if (fluid_tool != 6)
			{
				begin_property("Brush radius");
				ImGui::DragInt("##fluid_brush_radius", &fluid_brush_radius, 1.0f, 1,
				               max_brush_radius, "%d px", ImGuiSliderFlags_AlwaysClamp);
			}

			if (fluid_tool == 0)
			{
				begin_property("Smoke color");
				ImGui::ColorEdit4("##fluid_smoke_color", fluid_smoke_color);
			}
			else if (fluid_tool == 1)
			{
				begin_property("Velocity strength");
				imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_velocity_strength",
				    &fluid_velocity_strength, 0.0f, 10.0f, "%.2f");
			}
			else if (fluid_tool == 4)
			{
				begin_property("Radial strength");
				imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_radial_strength",
				    &fluid_radial_velocity_strength, -100.0f, 100.0f, "%.2f");
			}
			else if (fluid_tool == 5)
			{
				begin_property("Emitter velocity");
				ImGui::DragFloat2("##fluid_emitter_velocity", fluid_emitter_velocity_direction,
				                  0.08f, -10.0f, 10.0f, "%.2f",
				                  ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
				begin_property("Emitter color");
				ImGui::ColorEdit4("##fluid_emitter_color", fluid_emitter_color);
			}
			else if (fluid_tool == 6)
			{
				if (!fluid_tool_enabled)
				{
					begin_property("Pretty smoke");
					ImGui::TextDisabled("Enable the tool to tune its trail.");
				}
				else
				{
					const char *pretty_smoke_presets[] = {"Nebula", "Aurora", "Ember", "Rainbow", "Custom"};
					begin_property("Palette");
					if (ImGui::Combo("##pretty_smoke_palette", &pretty_smoke_preset,
					                 pretty_smoke_presets, IM_ARRAYSIZE(pretty_smoke_presets)))
					{
						switch (pretty_smoke_preset)
						{
							case 0:
								pretty_smoke_base_color[0] = 0.34f;
								pretty_smoke_base_color[1] = 0.08f;
								pretty_smoke_base_color[2] = 0.90f;
								pretty_smoke_opacity      = 0.30f;
								pretty_smoke_color_spread  = 0.10f;
								pretty_smoke_turbulence   = 0.18f;
								break;
							case 1:
								pretty_smoke_base_color[0] = 0.04f;
								pretty_smoke_base_color[1] = 0.86f;
								pretty_smoke_base_color[2] = 0.56f;
								pretty_smoke_opacity      = 0.28f;
								pretty_smoke_color_spread  = 0.18f;
								pretty_smoke_turbulence   = 0.24f;
								break;
							case 2:
								pretty_smoke_base_color[0] = 1.00f;
								pretty_smoke_base_color[1] = 0.14f;
								pretty_smoke_base_color[2] = 0.02f;
								pretty_smoke_opacity      = 0.36f;
								pretty_smoke_color_spread  = 0.045f;
								pretty_smoke_turbulence   = 0.12f;
								break;
							case 3:
								pretty_smoke_base_color[0] = 1.00f;
								pretty_smoke_base_color[1] = 0.12f;
								pretty_smoke_base_color[2] = 0.30f;
								pretty_smoke_opacity      = 0.30f;
								pretty_smoke_color_spread  = 0.50f;
								pretty_smoke_turbulence   = 0.22f;
								break;
							default:
								break;
						}
					}

					begin_property("Base color");
					if (ImGui::ColorEdit3("##pretty_smoke_base_color", pretty_smoke_base_color))
					{
						pretty_smoke_preset = 4;
					}
					begin_property("Opacity");
					if (imgui_renderer_ui::Drag_Logarithmic_Float("##pretty_smoke_opacity",
					    &pretty_smoke_opacity, 0.01f, 1.0f, "%.2f"))
					{
						pretty_smoke_preset = 4;
					}
					begin_property("Brush radius");
					ImGui::DragInt("##pretty_smoke_brush_radius", &pretty_smoke_brush_radius,
					               1.0f, 1, max_brush_radius, "%d px", ImGuiSliderFlags_AlwaysClamp);
					begin_property("Flow strength");
					imgui_renderer_ui::Drag_Logarithmic_Float("##pretty_smoke_flow_strength",
					    &pretty_smoke_flow_strength, 0.0f, 2.0f, "%.2f");
					begin_property("Color spread");
					if (imgui_renderer_ui::Drag_Logarithmic_Float("##pretty_smoke_color_spread",
					    &pretty_smoke_color_spread, 0.0f, 0.5f, "%.3f"))
					{
						pretty_smoke_preset = 4;
					}
					begin_property("Trail smoothness");
					ImGui::SliderFloat("##pretty_smoke_trail_smoothness", &pretty_smoke_trail_smoothness,
					                   0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
					begin_property("Turbulence");
					if (ImGui::SliderFloat("##pretty_smoke_turbulence", &pretty_smoke_turbulence,
					                       0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic))
					{
						pretty_smoke_preset = 4;
					}
				}
			}
			else if (fluid_tool == 7)
			{
				begin_property("Pressure strength");
				imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_pressure_strength",
				    &fluid_pressure_strength, -100.0f, 100.0f, "%.2f");
			}

			begin_property("Random force");
			const float add_button_width = 42.0f;
			ImGui::SetNextItemWidth(std::max(60.0f, ImGui::GetContentRegionAvail().x -
			                                            add_button_width - ImGui::GetStyle().ItemSpacing.x));
			ImGui::DragInt("##random_velocity_scale", &random_velocity_scale, 1.0f, 1,
			               1000, "%d", ImGuiSliderFlags_AlwaysClamp);
			ImGui::SameLine();
			if (ImGui::Button("Add", ImVec2(add_button_width, 0.0f)))
			{
				run_simulation_action(CodeCuda::FluidSimulation::C_AddRandomVelocity(random_velocity_scale));
			}
			ImGui::EndTable();
		}

		ImGui::TextDisabled("Left-click + shift and drag over the viewport to apply the selected tool.");

		const ImVec2 mouse_position     = ImGui::GetMousePos();
		const float  viewport_width     = std::max(1.0f, scene_viewport_max.x - scene_viewport_min.x);
		const float  viewport_height    = std::max(1.0f, scene_viewport_max.y - scene_viewport_min.y);
		const bool   mouse_over_viewport = scene_viewport_valid && scene_viewport_hovered;
		const int    active_brush_radius = fluid_tool == 6 ? pretty_smoke_brush_radius : fluid_brush_radius;
		if (fluid_tool_enabled && mouse_over_viewport)
		{
			const float radius_pixels = std::max(
			    2.0f, active_brush_radius * 0.5f *
			              (viewport_width / std::max(1, CodeCuda::FluidSimulation::s_width) +
			               viewport_height / std::max(1, CodeCuda::FluidSimulation::s_height)));
			ImGui::GetForegroundDrawList()->AddCircle(
			    mouse_position, radius_pixels,
			    ImGui::GetColorU32(imgui_renderer_ui::Accent_Color()), 48, 1.5f);
		}
		if (fluid_tool_enabled && mouse_over_viewport
		    && ImGui::IsKeyDown(ImGuiKey_LeftShift) && ImGui::IsMouseDown(ImGuiMouseButton_Left))
		{
			const float u = glm::clamp(
			    (mouse_position.x - scene_viewport_min.x) / viewport_width, 0.0f, 1.0f);
			const float v = glm::clamp(
			    1.0f - (mouse_position.y - scene_viewport_min.y) / viewport_height, 0.0f, 1.0f);
			const int x_position = static_cast<int>(u * static_cast<float>(CodeCuda::FluidSimulation::s_width - 1));
			const int y_position = static_cast<int>(v * static_cast<float>(CodeCuda::FluidSimulation::s_height - 1));

			switch (fluid_tool)
			{
				case 0:
					run_simulation_action(CodeCuda::FluidSimulation::C_AddSmoke(x_position, y_position, fluid_brush_radius,
					                                                          fluid_smoke_color[0], fluid_smoke_color[1],
					                                                          fluid_smoke_color[2], fluid_smoke_color[3]));
					break;
				case 1:
				{
					const ImVec2 mouse_delta = ImGui::GetIO().MouseDelta;
					const float  velocity_x  = mouse_delta.x * static_cast<float>(CodeCuda::FluidSimulation::s_width) / viewport_width;
					const float  velocity_y  = mouse_delta.y * static_cast<float>(CodeCuda::FluidSimulation::s_height) / viewport_height;
					run_simulation_action(CodeCuda::FluidSimulation::C_AddVelocity(x_position, y_position, fluid_brush_radius,
					                                                             velocity_x * fluid_velocity_strength,
					                                                             -velocity_y * fluid_velocity_strength));
					break;
				}
				case 2:
					run_simulation_action(CodeCuda::FluidSimulation::C_SetSolid(x_position, y_position, fluid_brush_radius, true));
					break;
				case 3:
					run_simulation_action(CodeCuda::FluidSimulation::C_SetSolid(x_position, y_position, fluid_brush_radius, false));
					break;
				case 4:
					run_simulation_action(CodeCuda::FluidSimulation::C_AddRadialVelocity(x_position, y_position, fluid_brush_radius,
					                                                                   fluid_radial_velocity_strength));
					break;
				case 6:
				{
					auto *cuda_node = render_graph ? render_graph->Get_Node("cuda_smoke_node") : nullptr;
					if (!cuda_node || !cuda_node->cuda_pipeline || !cuda_node->cuda_pipeline->context)
					{
						simulation_action_fail = true;
						break;
					}
					Add_Smoke_Pretty(cuda_node->cuda_pipeline->context,
					               glm::vec2(u * 1023.0f, (1.0f - v) * 1023.0f));
					simulation_action_fail = false;
					break;
				}
				case 7:
					run_simulation_action(CodeCuda::FluidSimulation::C_AddPressure(
					    x_position, y_position, fluid_brush_radius, fluid_pressure_strength));
					break;
				default:
					break;
			}
		}
		if (fluid_tool != 6 || !fluid_tool_enabled || !mouse_over_viewport ||
		    !ImGui::IsMouseDown(ImGuiMouseButton_Right))
		{
			pretty_smoke_stroke_active = false;
		}
		if (fluid_tool_enabled && mouse_over_viewport &&
		    ImGui::IsMouseClicked(ImGuiMouseButton_Right))
		{
			const float u = glm::clamp(
			    (mouse_position.x - scene_viewport_min.x) / viewport_width, 0.0f, 1.0f);
			const float v = glm::clamp(
			    1.0f - (mouse_position.y - scene_viewport_min.y) / viewport_height, 0.0f, 1.0f);
			const int x_position = static_cast<int>(u * static_cast<float>(CodeCuda::FluidSimulation::s_width - 1));
			const int y_position = static_cast<int>(v * static_cast<float>(CodeCuda::FluidSimulation::s_height - 1));
			switch (fluid_tool)
			{
				case 5:
				{
					glm::vec4 col = glm::make_vec4(fluid_emitter_color);
					glm::vec2 vel = glm::make_vec2(fluid_emitter_velocity_direction);
					emitters.emplace_back(Emitter{col, vel, fluid_brush_radius, x_position, y_position});
					break;
				}
				default:
					break;
			}
		}
		if (simulation_action_fail)
		{
			ImGui::TextDisabled("The last simulation action failed.");
		}

		const std::string emitter_section_label =
		    "Emitters (" + std::to_string(emitters.size()) + ")###fluid_emitters";
		if (imgui_renderer_ui::Section_Header(emitter_section_label.c_str()))
		{
			if (emitters.empty())
			{
				ImGui::TextDisabled("Choose Add Emitter, then right-click the viewport.");
			}
			int emitter_to_remove = -1;

			for (int i = 0; i < static_cast<int>(emitters.size()); ++i)
			{
				ImGui::PushID(i);
				auto &active_emitter = emitters[i];

				if (ImGui::TreeNode("Emitter", "Emitter %d", i + 1))
				{
					imgui_renderer_ui::Drag_Grid_Position("X", active_emitter.x_pos,
					                                      CodeCuda::FluidSimulation::s_width - 1);
					imgui_renderer_ui::Drag_Grid_Position("Y", active_emitter.y_pos,
					                                      CodeCuda::FluidSimulation::s_height - 1);
					ImGui::DragInt("Radius", &active_emitter.radius, 1.0f, 1,
					               std::max(CodeCuda::FluidSimulation::s_width, CodeCuda::FluidSimulation::s_height));
					ImGui::DragFloat2("Velocity", &active_emitter.velocity.x, 0.08f,
					                  -10.0f, 10.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
					ImGui::ColorEdit4("Color", &active_emitter.color.x);

					if (ImGui::Button("Remove emitter"))
					{
						emitter_to_remove = i;
					}
					ImGui::TreePop();
				}
				ImGui::PopID();
			}

			if (emitter_to_remove >= 0)
			{
				emitters.erase(emitters.begin() + emitter_to_remove);
			}
		}

		static int  resolution_width         = CodeCuda::FluidSimulation::s_width;
		static int  resolution_height        = CodeCuda::FluidSimulation::s_height;
		static bool resolution_change_pending = false;
		static bool resolution_update_failed  = false;

		if (!resolution_change_pending)
		{
			resolution_width  = CodeCuda::FluidSimulation::s_width;
			resolution_height = CodeCuda::FluidSimulation::s_height;
		}

		auto begin_settings_property = [](const char *label) {
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label);
			ImGui::TableSetColumnIndex(1);
			ImGui::SetNextItemWidth(-1.0f);
		};
		auto snap_dragged_resolution = [](int resolution) {
			constexpr int resolution_step = 32;
			return std::clamp(
			    ((resolution + resolution_step / 2) / resolution_step) * resolution_step,
			    resolution_step,
			    4096);
		};

		bool width_changed  = false;
		bool width_active   = false;
		bool height_changed = false;
		bool height_active  = false;
		if (imgui_renderer_ui::Section_Header("Resolution###fluid_resolution"))
		{
			if (ImGui::BeginTable("##fluid_resolution_properties", 2,
			                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
			{
				ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
				ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
				begin_settings_property("Width");
				width_changed = ImGui::DragInt("##fluid_resolution_width", &resolution_width,
				                              32.0f, 1, 4096, "%d",
				                              ImGuiSliderFlags_AlwaysClamp);
				width_active  = ImGui::IsItemActive();
				if (width_changed && width_active && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
				{
					resolution_width = snap_dragged_resolution(resolution_width);
				}
				begin_settings_property("Height");
				height_changed = ImGui::DragInt("##fluid_resolution_height", &resolution_height,
				                               32.0f, 1, 4096, "%d",
				                               ImGuiSliderFlags_AlwaysClamp);
				height_active  = ImGui::IsItemActive();
				if (height_changed && height_active && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
				{
					resolution_height = snap_dragged_resolution(resolution_height);
				}
				ImGui::EndTable();
			}
		}
		resolution_change_pending |= width_changed || height_changed;

		if (resolution_change_pending && !width_active && !height_active)
		{
			resolution_update_failed =
			    CodeCuda::FluidSimulation::C_SetSimulationResolution(resolution_width, resolution_height) != CodeCuda::C_Res::OK;
			resolution_change_pending = false;
		}
		if (resolution_update_failed)
		{
			ImGui::TextColored(ImVec4(0.95f, 0.38f, 0.42f, 1.0f),
			                   "Unable to update fluid simulation resolution.");
		}

		if (imgui_renderer_ui::Section_Header("Simulation###fluid_simulation",
		                            ImGuiTreeNodeFlags_DefaultOpen))
		{
			if (ImGui::BeginTable("##fluid_simulation_properties", 2,
			                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
			{
				ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
				ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
				begin_settings_property("Density");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_density",
				    &fluid_sim_params.density, 0.001f, 100.0f, "%.3f");
				begin_settings_property("Velocity dissipation");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_velocity_dissipation",
				    &fluid_sim_params.velocity_dissipation, 0.0f, 0.2f, "%.3f");
				begin_settings_property("Smoke dissipation");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_smoke_dissipation",
				    &fluid_sim_params.smoke_dissipation, 0.0f, 0.2f, "%.3f");

				int time_step_denominator = fluid_sim_params.dt > 0.0f ? static_cast<int>((1.0f / fluid_sim_params.dt) + 0.5f) : 120;
				begin_settings_property("Time step");
				if (ImGui::DragInt("##fluid_time_step", &time_step_denominator, 1.0f,
				                   1, 10000, "1 / %d", ImGuiSliderFlags_AlwaysClamp))
				{
					fluid_sim_params.dt = 1.0f / static_cast<float>(time_step_denominator);
					params_changed     = true;
				}
				begin_settings_property("Gravity");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_gravity",
				    &fluid_sim_params.g, -100.0f, 100.0f, "%.3f");
				begin_settings_property("Wind speed");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_wind_speed",
				    &fluid_sim_params.wind_speed, -100.0f, 100.0f, "%.3f");
				begin_settings_property("Viscosity");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_viscosity",
				    &fluid_sim_params.viscosity, 0.0f, 100.0f, "%.3f");
				begin_settings_property("Smoke diffusion");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_smoke_diffusion",
				    &fluid_sim_params.smoke_diffuse_coef, 0.0f, 100.0f, "%.3f");
				ImGui::EndTable();
			}
		}

		if (imgui_renderer_ui::Section_Header("Solver###fluid_solver"))
		{
			if (ImGui::BeginTable("##fluid_solver_properties", 2,
			                      ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings))
			{
				ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, 140.0f);
				ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);
				begin_settings_property("SOR weight");
				params_changed |= imgui_renderer_ui::Drag_Logarithmic_Float("##fluid_sor_weight",
				    &fluid_sim_params.weight_sor, 0.0f, 2.0f, "%.3f");
				begin_settings_property("GPU iterations");
				params_changed |= ImGui::DragInt("##fluid_gpu_iterations",
				                                &fluid_sim_params.total_iter_gpu, 1.0f,
				                                1, 10000, "%d", ImGuiSliderFlags_AlwaysClamp);
				begin_settings_property("CPU iterations");
				params_changed |= ImGui::DragInt("##fluid_cpu_iterations",
				                                &fluid_sim_params.total_iter_cpu, 1.0f,
				                                1, 10000, "%d", ImGuiSliderFlags_AlwaysClamp);
				begin_settings_property("Debug output");
				params_changed |= ImGui::Checkbox("##fluid_debug", &fluid_sim_params.debug);
				ImGui::EndTable();
			}
		}

		if (params_changed && CodeCuda::FluidSimulation::C_SetSimulationParams(&fluid_sim_params) != CodeCuda::C_Res::OK)
		{
			ImGui::TextDisabled("Unable to update fluid simulation parameters.");
		}
	}

	void Set_Style()
	{
		imgui_renderer_ui::Apply_Debugger_Theme();
		fonts = imgui_renderer_ui::Configure_Fonts(systems::Os::Get_Instance()->Get_Engine_Resources_Path());
	}
	void Display_General_Engine_Info()
	{
		Display_Engine_Info();
		Display_All_Textures();
	}

	void Display_Engine_Info()
	{
		auto     *queue_worker_manager = core->queue_worker_manager.get();
		const int engine_queue_count   = static_cast<int>(queue_worker_manager->workers_queues.size());
		const int render_node_count    = static_cast<int>(render_graph->sorted_by_dep_nodes.size());
		const int queue_batch_count    = static_cast<int>(render_graph->sorted_queue_batches.size());
		int       active_node_count    = 0;
		for (const auto *node : render_graph->sorted_by_dep_nodes)
		{
			if (node && node->active)
			{
				active_node_count++;
			}
		}

		if (ImGui::BeginTable("engine_summary", 4, ImGuiTableFlags_SizingStretchSame |
		                      ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_BordersInnerH))
		{
			ImGui::TableSetupColumn("Queues");
			ImGui::TableSetupColumn("Render passes");
			ImGui::TableSetupColumn("Active passes");
			ImGui::TableSetupColumn("Queue batches");
			ImGui::TableHeadersRow();
			ImGui::TableNextColumn();
			ImGui::Text("%d", engine_queue_count);
			ImGui::TableNextColumn();
			ImGui::Text("%d", render_node_count);
			ImGui::TableNextColumn();
			ImGui::Text("%d", active_node_count);
			ImGui::TableNextColumn();
			ImGui::Text("%d", queue_batch_count);
			ImGui::EndTable();
		}

		ImGui::SeparatorText("Queue Members");
		if (ImGui::BeginTable("engine_queue_members", 8,
		                      ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInnerH |
		                          ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable |
		                          ImGuiTableFlags_ScrollX | ImGuiTableFlags_SizingFixedFit))
		{
			ImGui::TableSetupColumn("Name");
			ImGui::TableSetupColumn("Family");
			ImGui::TableSetupColumn("Main Thread");
			ImGui::TableSetupColumn("Cmd Pools");
			ImGui::TableSetupColumn("Cmds/Pool");
			ImGui::TableSetupColumn("Active Cmd");
			ImGui::TableSetupColumn("Current Pool");
			ImGui::TableSetupColumn("Queue Handle");
			ImGui::TableHeadersRow();

			for (auto &queue_pair : queue_worker_manager->workers_queues)
			{
				const auto &queue = queue_pair.second;
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::Text("%s", queue.name.c_str());
				ImGui::TableSetColumnIndex(1);
				ImGui::Text("%d", queue.family_index);
				ImGui::TableSetColumnIndex(2);
				ImGui::Text("%s", queue.is_main_threat ? "true" : "false");
				ImGui::TableSetColumnIndex(3);
				ImGui::Text("%d", queue.cmds_pool_size);
				ImGui::TableSetColumnIndex(4);
				ImGui::Text("%d", queue.per_cmd_pool_size);
				ImGui::TableSetColumnIndex(5);
				ImGui::Text("%d", queue.active_cmd_idx);
				ImGui::TableSetColumnIndex(6);
				ImGui::Text("%d", queue.current_pool_cmd_idx);
				ImGui::TableSetColumnIndex(7);
				ImGui::Text("%p", static_cast<VkQueue>(queue.queue_handle));
			}
			ImGui::EndTable();
		}

		ImGui::SeparatorText("Sorted Node Order");
		if (ImGui::BeginTable("sorted_node_order", 4,
		                      ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInnerH |
		                          ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable))
		{
			ImGui::TableSetupColumn("Order", ImGuiTableColumnFlags_WidthFixed, 64.0f);
			ImGui::TableSetupColumn("Pass", ImGuiTableColumnFlags_WidthStretch);
			ImGui::TableSetupColumn("Queue", ImGuiTableColumnFlags_WidthStretch);
			ImGui::TableSetupColumn("State", ImGuiTableColumnFlags_WidthFixed, 84.0f);
			ImGui::TableHeadersRow();
			for (int i = 0; i < render_graph->sorted_by_dep_nodes.size(); ++i)
			{
				auto *node = render_graph->sorted_by_dep_nodes[i];
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::Text("%02d", i);
				ImGui::TableSetColumnIndex(1);
				ImGui::TextUnformatted(node ? node->pass_name.c_str() : "Unavailable");
				ImGui::TableSetColumnIndex(2);
				ImGui::TextUnformatted(node ? node->worker_queue_name.c_str() : "-");
				ImGui::TableSetColumnIndex(3);
				const bool node_active = node && node->active;
				ImGui::TextColored(node_active ? imgui_renderer_ui::Success_Color() : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),
				                   "%s", node_active ? "Active" : "Inactive");
			}
			ImGui::EndTable();
		}

		Display_Render_Graph_Dag();

		Display_Queue_Execution_Timeline();
	}

	void Cluster_Renderer_Info()
	{
		ImGui::SeparatorText("Light Info");

		float speed = 0.01f;
		for (auto &point_light : cluster_renderer->point_lights)
		{
			if (point_light.pos.y >= 20.0f)
			{
				point_light.pos.y = 0;
			}
			point_light.pos += glm::vec3(0.0f, 1.0f, 0.0f) * speed;
			point_light.Calculate_Q_Attenuation_From_Radius();
		}
		static float point_light_radiuses = 1.0f;
		if (ImGui::SliderFloat("Point lights Radiuses", &point_light_radiuses, 1.0f, 20.0f,
		                       "%.3f", ImGuiSliderFlags_Logarithmic))
		{
			for (auto &point_light : cluster_renderer->point_lights)
			{
				point_light.radius = point_light_radiuses;
				point_light.Calculate_Q_Attenuation_From_Radius();
			}
		}
		static float point_quadratic_attenuation = 1.0f;
		if (ImGui::SliderFloat("Point lights Quadratic Attenuation", &point_quadratic_attenuation, 1.0f, 30.0f,
		                       "%.3f", ImGuiSliderFlags_Logarithmic))
		{
			for (auto &point_light : cluster_renderer->point_lights)
			{
				point_light.q_attenuation = point_quadratic_attenuation;
				point_light.Calculate_Radius_From_Params();
				point_light_radiuses = point_light.radius;
			}
		}
		static float point_light_linear_attenuation = 1.0f;
		if (ImGui::SliderFloat("Point lights Linear Attenuation", &point_light_linear_attenuation, 1.0f, 30.0f,
		                       "%.3f", ImGuiSliderFlags_Logarithmic))
		{
			for (auto &point_light : cluster_renderer->point_lights)
			{
				point_light.l_attenuation = point_light_linear_attenuation;
				point_light.Calculate_Radius_From_Params();
				point_light_radiuses = point_light.radius;
			}
		}
		static float point_light_intensity = 1.0f;
		if (ImGui::SliderFloat("Point lights Intensity", &point_light_intensity, 0.0f, 30.0f,
		                       "%.3f", ImGuiSliderFlags_Logarithmic))
		{
			for (auto &point_light : cluster_renderer->point_lights)
			{
				point_light.intensity = point_light_intensity;
				point_light.Calculate_Radius_From_Params();
				point_light_radiuses = point_light.radius;
			}
		}

		ImGui::SeparatorText("Tile/Cluster renderer");

		static int x_tile_size_px = 256;
		static int y_tile_size_px = 256;
		static int z_slices_size = 24;

		if (ImGui::SliderInt("x tile size (px): ", &x_tile_size_px, 32, 512,
		                     "%d", ImGuiSliderFlags_Logarithmic))
		{
			cluster_renderer->x_tile_size_px = x_tile_size_px;
		}
		if (ImGui::SliderInt("y tile size (px): ", &y_tile_size_px, 32, 512,
		                     "%d", ImGuiSliderFlags_Logarithmic))
		{
			cluster_renderer->y_tile_size_px = y_tile_size_px;
		}
		if (ImGui::SliderInt("number of z slices: ", &z_slices_size, 1, 28))
		{
			cluster_renderer->z_slices_size = z_slices_size;
		}

		ImGui::SeparatorText("Cull Info");

		std::string cull_count = "Cull Count: " + std::to_string(Rendering_Res_Manager::Get_Instance()->cull_count) + " / " + std::to_string(Rendering_Res_Manager::Get_Instance()->indirect_draws_cmd_infos.size());

		ImGui::Text("%s", cull_count.c_str());

		ImGui::SeparatorText("First Person Camera Info");
		imgui_renderer_ui::Camera_Speed_Slider(cluster_renderer->camera);

		std::string camera_pos = "Position: (" + std::to_string(cluster_renderer->camera.position.x) + ", " + std::to_string(cluster_renderer->camera.position.y) + ", " + std::to_string(cluster_renderer->camera.position.z) + ")";

		std::string camera_forward = "Forward: (" + std::to_string(cluster_renderer->camera.forward.x) + ", " + std::to_string(cluster_renderer->camera.forward.y) + ", " + std::to_string(cluster_renderer->camera.forward.z) + ")";
		std::string camera_right   = "Right: (" + std::to_string(cluster_renderer->camera.right.x) + ", " + std::to_string(cluster_renderer->camera.right.y) + ", " + std::to_string(cluster_renderer->camera.right.z) + ")";
		std::string camera_up      = "Up: (" + std::to_string(cluster_renderer->camera.up.x) + ", " + std::to_string(cluster_renderer->camera.up.y) + ", " + std::to_string(cluster_renderer->camera.up.z) + ")";

		ImGui::Text("%s", camera_pos.c_str());
		ImGui::Text("%s", camera_forward.c_str());
		ImGui::Text("%s", camera_right.c_str());
		ImGui::Text("%s", camera_up.c_str());

		ImGui::SeparatorText("Virtual Cam Info");
		static bool detached_cam = false;
		if (ImGui::Checkbox("Debug Cull", &detached_cam))
		{
			if (detached_cam)
			{
				cluster_renderer->debug_cam.position = cluster_renderer->camera.position;
				cluster_renderer->debug_cam.yaw      = cluster_renderer->camera.yaw;
				cluster_renderer->debug_cam.pitch    = cluster_renderer->camera.pitch;
			}
		}
		if (detached_cam)
		{
			cluster_renderer->curr_camera = &cluster_renderer->debug_cam;
			cluster_renderer->debug_cam.Update_Cam();
			cluster_renderer->debug_cam.Rotate_Camera();
			static float yaw   = cluster_renderer->debug_cam.yaw;
			static float pitch = cluster_renderer->debug_cam.pitch;

			if (ImGui::SliderFloat("Yaw", &yaw, 0.0f, 360.0f))
			{
				cluster_renderer->debug_cam.yaw = yaw;
			}
			if (ImGui::SliderFloat("Pitch", &pitch, 0.0f, 360.0f))
			{
				cluster_renderer->debug_cam.pitch = pitch;
			}
			static float pos[3] = {
			    cluster_renderer->debug_cam.position.x, cluster_renderer->debug_cam.position.y,
			    cluster_renderer->debug_cam.position.z};

			if (ImGui::Button("Snap Cam to view", {50, 50}))
			{
				cluster_renderer->debug_cam.position = cluster_renderer->camera.position;
				cluster_renderer->debug_cam.yaw      = cluster_renderer->camera.yaw;
				cluster_renderer->debug_cam.pitch    = cluster_renderer->camera.pitch;
			};
			cluster_renderer->debug_cam.Update_Cam();
			cluster_renderer->debug_cam.Rotate_Camera();
		}
		else
		{
			cluster_renderer->curr_camera = &cluster_renderer->camera;
		}

		struct Node_Info
		{
			bool       *active;
			std::string name;
		};
		static std::vector<Node_Info> node_infos;

		for (auto &node : core->render_graph_ref->sequential_render_nodes)
		{
			node_infos.emplace_back(Node_Info{&node->active, node->pass_name});
		}

		ImGui::SeparatorText("Render Nodes");
		for (auto &node_info : node_infos)
		{
			if (node_info.name == "BlitterNode")
			{
				continue;
			}
			std::string name = "Node: " + node_info.name;
			ImGui::Checkbox(name.c_str(), node_info.active);
		}
		node_infos.clear();
	}

	void Display_Render_Graph_Dag();

	void Display_Queue_Execution_Timeline()
	{
		ImGui::SeparatorText("Queue Execution Timeline");

		if (render_graph->sorted_queue_batches.empty())
		{
			ImGui::Text("No queue batches");
			return;
		}

		static int selected_batch_idx = 0;
		if (selected_batch_idx < 0 || selected_batch_idx >= render_graph->sorted_queue_batches.size())
		{
			selected_batch_idx = 0;
		}

		std::vector<std::string>   queue_names;
		std::map<std::string, int> queue_lane_by_name;
		std::map<std::string, int> queue_batch_count;
		std::map<std::string, int> queue_node_count;
		int                        total_node_count  = 0;
		int                        active_node_count = 0;
		int                        empty_batch_count = 0;
		for (const auto &batch : render_graph->sorted_queue_batches)
		{
			if (!queue_lane_by_name.contains(batch.queue_name))
			{
				queue_lane_by_name[batch.queue_name] = static_cast<int>(queue_names.size());
				queue_names.push_back(batch.queue_name);
			}
			queue_batch_count[batch.queue_name]++;
			if (batch.sorted_nodes.empty())
			{
				empty_batch_count++;
			}
			for (auto *node : batch.sorted_nodes)
			{
				if (!node)
				{
					continue;
				}
				total_node_count++;
				queue_node_count[batch.queue_name]++;
				if (node->active)
				{
					active_node_count++;
				}
			}
		}

		ImGui::Text("Batches: %d | Queues: %d | Nodes: %d | Active nodes: %d | Empty batches: %d",
		            static_cast<int>(render_graph->sorted_queue_batches.size()),
		            static_cast<int>(queue_names.size()),
		            total_node_count,
		            active_node_count,
		            empty_batch_count);

		const ImU32 queue_colors[] = {
		    IM_COL32(14, 23, 36, 255),
		    IM_COL32(19, 29, 30, 255),
		    IM_COL32(25, 24, 37, 255),
		    IM_COL32(18, 31, 46, 255),
		    IM_COL32(28, 27, 20, 255),
		    IM_COL32(25, 28, 32, 255),
		};
		const ImU32 lane_fill      = ImGui::GetColorU32(ImGuiCol_ChildBg);
		const ImU32 lane_border    = ImGui::GetColorU32(ImGuiCol_Border);
		const ImU32 selected_color = ImGui::GetColorU32(ImGuiCol_TabSelectedOverline);
		const ImU32 node_fill      = ImGui::GetColorU32(ImGuiCol_FrameBg);
		const ImU32 inactive_fill  = lane_fill;
		const ImU32 empty_fill     = ImGui::GetColorU32(ImGuiCol_WindowBg);
		const ImU32 text_color     = ImGui::GetColorU32(ImGuiCol_Text);
		const ImU32 muted_color    = ImGui::GetColorU32(ImGuiCol_TextDisabled);

		const float  label_width  = 150.0f;
		const float  lane_height  = 94.0f;
		const float  batch_gap    = 18.0f;
		const float  batch_height = 62.0f;
		const float  node_height  = 20.0f;
		const ImVec2 padding(18.0f, 18.0f);

		float timeline_width = label_width + padding.x * 2.0f;
		for (const auto &batch : render_graph->sorted_queue_batches)
		{
			timeline_width += std::max(170.0f, 74.0f * std::max(1, static_cast<int>(batch.sorted_nodes.size()))) + batch_gap;
		}
		float timeline_height = padding.y * 2.0f + std::max(1, static_cast<int>(queue_names.size())) * lane_height;

		ImGui::BeginChild("queue_execution_timeline_canvas", ImVec2(0.0f, 320.0f), true, ImGuiWindowFlags_HorizontalScrollbar);
		ImDrawList *draw_list = ImGui::GetWindowDrawList();
		ImVec2      origin   = ImGui::GetCursorScreenPos();

		for (int lane = 0; lane < queue_names.size(); ++lane)
		{
			float  y = origin.y + padding.y + lane * lane_height;
			ImVec2 lane_min(origin.x + padding.x, y);
			ImVec2 lane_max(origin.x + timeline_width - padding.x, y + lane_height - 12.0f);
			draw_list->AddRectFilled(lane_min, lane_max, lane_fill);
			draw_list->AddRect(lane_min, lane_max, lane_border);
			draw_list->AddText(ImVec2(lane_min.x + 10.0f, lane_min.y + 9.0f), text_color, queue_names[lane].c_str());
			std::string lane_meta = "batches " + std::to_string(queue_batch_count[queue_names[lane]]) +
			                       " | nodes " + std::to_string(queue_node_count[queue_names[lane]]);
			draw_list->AddText(ImVec2(lane_min.x + 10.0f, lane_min.y + 30.0f), muted_color, lane_meta.c_str());
		}

		float x_cursor = origin.x + padding.x + label_width;
		for (int batch_idx = 0; batch_idx < render_graph->sorted_queue_batches.size(); ++batch_idx)
		{
			const auto &batch      = render_graph->sorted_queue_batches[batch_idx];
			int         lane       = queue_lane_by_name.at(batch.queue_name);
			float       batch_width = std::max(170.0f, 74.0f * std::max(1, static_cast<int>(batch.sorted_nodes.size())));
			float       y          = origin.y + padding.y + lane * lane_height + 14.0f;
			ImVec2      min_pos(x_cursor, y);
			ImVec2      max_pos(x_cursor + batch_width, y + batch_height);
			bool        selected = selected_batch_idx == batch_idx;
			ImU32       fill     = batch.sorted_nodes.empty() ? empty_fill : queue_colors[lane % IM_ARRAYSIZE(queue_colors)];

			draw_list->AddRectFilled(min_pos, max_pos, fill);
			draw_list->AddRect(min_pos, max_pos, selected ? selected_color : lane_border, 0.0f, 0, selected ? 2.0f : 1.0f);

			std::string batch_title = "#" + std::to_string(batch_idx) + " batch " + std::to_string(batch.id);
			draw_list->AddText(ImVec2(min_pos.x + 9.0f, min_pos.y + 7.0f), text_color, batch_title.c_str());
			std::string batch_meta = "pool " + std::to_string(batch.pool_id_used) + " | nodes " + std::to_string(batch.sorted_nodes.size());
			draw_list->AddText(ImVec2(min_pos.x + 9.0f, min_pos.y + 26.0f), muted_color, batch_meta.c_str());

			if (batch.sorted_nodes.empty())
			{
				draw_list->AddText(ImVec2(min_pos.x + 9.0f, min_pos.y + 45.0f), muted_color, "no render nodes");
			}
			else
			{
				float node_x = min_pos.x + 9.0f;
				for (int node_idx = 0; node_idx < batch.sorted_nodes.size(); ++node_idx)
				{
					engine::Render_Graph_Node *node      = batch.sorted_nodes[node_idx];
					float            chip_width = std::min(96.0f, std::max(48.0f, (batch_width - 18.0f) / static_cast<float>(batch.sorted_nodes.size()) - 4.0f));
					ImVec2           chip_min(node_x, min_pos.y + 41.0f);
					ImVec2           chip_max(node_x + chip_width, chip_min.y + node_height);
					draw_list->AddRectFilled(chip_min, chip_max, node && node->active ? node_fill : inactive_fill);
					std::string node_label = node ? node->pass_name : "null";
					if (node_label.size() > 10)
					{
						node_label = node_label.substr(0, 9) + ".";
					}
					draw_list->AddText(ImVec2(chip_min.x + 5.0f, chip_min.y + 3.0f), text_color, node_label.c_str());
					node_x += chip_width + 4.0f;
				}
			}

			ImGui::SetCursorScreenPos(min_pos);
			ImGui::PushID(batch_idx);
			if (ImGui::InvisibleButton("queue_batch_hitbox", ImVec2(batch_width, batch_height)))
			{
				selected_batch_idx = batch_idx;
			}
			if (ImGui::IsItemHovered())
			{
				ImGui::BeginTooltip();
				ImGui::Text("Batch index: %d", batch_idx);
				ImGui::Text("Batch id: %d", batch.id);
				ImGui::Text("Queue: %s", batch.queue_name.c_str());
				ImGui::Text("Pool id: %d", batch.pool_id_used);
				ImGui::Text("Nodes: %d", static_cast<int>(batch.sorted_nodes.size()));
				for (int node_idx = 0; node_idx < batch.sorted_nodes.size(); ++node_idx)
				{
					engine::Render_Graph_Node *node = batch.sorted_nodes[node_idx];
					ImGui::BulletText("%02d. %s%s", node_idx, node ? node->pass_name.c_str() : "null", node && !node->active ? " (inactive)" : "");
				}
				ImGui::EndTooltip();
			}
			ImGui::PopID();

			x_cursor += batch_width + batch_gap;
		}

		ImGui::SetCursorScreenPos(origin);
		ImGui::Dummy(ImVec2(timeline_width, timeline_height));
		ImGui::EndChild();

		const auto &selected_batch = render_graph->sorted_queue_batches[selected_batch_idx];
		ImGui::SeparatorText("Selected Queue Batch");
		if (ImGui::BeginTable("selected_queue_batch", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable))
		{
			ImGui::TableSetupColumn("Order");
			ImGui::TableSetupColumn("Pass");
			ImGui::TableSetupColumn("Queue");
			ImGui::TableSetupColumn("State");
			ImGui::TableSetupColumn("Dependencies");
			ImGui::TableHeadersRow();

			for (int node_idx = 0; node_idx < selected_batch.sorted_nodes.size(); ++node_idx)
			{
				engine::Render_Graph_Node *node = selected_batch.sorted_nodes[node_idx];
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::Text("%02d", node_idx);
				ImGui::TableSetColumnIndex(1);
				ImGui::Text("%s", node ? node->pass_name.c_str() : "null");
				ImGui::TableSetColumnIndex(2);
				ImGui::Text("%s", node ? node->worker_queue_name.c_str() : selected_batch.queue_name.c_str());
				ImGui::TableSetColumnIndex(3);
				ImGui::Text("%s", node && node->active ? "active" : "inactive");
				ImGui::TableSetColumnIndex(4);
				if (node && !node->dependencies.empty())
				{
					std::string dependencies;
					for (const auto &dependency : node->dependencies)
					{
						if (!dependencies.empty())
						{
							dependencies += ", ";
						}
						dependencies += dependency;
					}
					ImGui::TextWrapped("%s", dependencies.c_str());
				}
				else
				{
					ImGui::TextUnformatted("none");
				}
			}

			if (selected_batch.sorted_nodes.empty())
			{
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::Text("%d", selected_batch_idx);
				ImGui::TableSetColumnIndex(1);
				ImGui::TextUnformatted("no render nodes");
				ImGui::TableSetColumnIndex(2);
				ImGui::Text("%s", selected_batch.queue_name.c_str());
				ImGui::TableSetColumnIndex(3);
				ImGui::TextUnformatted("empty");
				ImGui::TableSetColumnIndex(4);
				ImGui::Text("batch id %d | pool %d", selected_batch.id, selected_batch.pool_id_used);
			}

			ImGui::EndTable();
		}
	}

	void Painting_Info()
	{
		ImGui::SliderInt("Brush Radius", &flat_renderer->painting_pc.radius, 1, 100,
		                     "%d", ImGuiSliderFlags_Logarithmic);

		static float color[4] = {1.0f, 1.0f, 1.0f, 1.0};
		if (ImGui::ColorEdit4("Brush Radius", color))
		{
			flat_renderer->painting_pc.color = glm::make_vec4(color);
		}
		ImGui::SliderInt("Layer", &flat_renderer->painting_pc.layer_selected, 0, 1);

		if (ImGui::Button("Clear Canvas"))
		{
			Resources_Manager::Get_Instance()->Request_Storage_Image_Clear("PaintingLayer");
			Resources_Manager::Get_Instance()->Request_Storage_Image_Clear("OccluderLayer");
			Resources_Manager::Get_Instance()->Request_Storage_Image_Clear("DebugRaysLayer");
		}
		for (int i = 0; i < flat_renderer->cascades_info.cascade_count; ++i)
		{
			std::string name = "radianceStorage_" + std::to_string(i);
			Resources_Manager::Get_Instance()->Request_Storage_Image_Clear(name);
		}
	}
	void Animator_Info()
	{
		int i = 0;
		for (const auto &animator_pair : Rendering_Res_Manager::Get_Instance()->animators_names)
		{
			auto        animator         = Rendering_Res_Manager::Get_Instance()->Get_Animator_By_Name(animator_pair.first);
			std::string frame_spacing_name = animator_pair.first + ": Frame Spacing";
			ImGui::SliderInt(frame_spacing_name.c_str(), &animator->frame_spacing, 1, 1000,
			                 "%d", ImGuiSliderFlags_Logarithmic);

			std::string frame_info = animator_pair.first + " Frames Info: " + std::to_string(animator->animation_info.current_frame) + " / " + std::to_string(animator->animation_info.frame_count);
			ImGui::Text("%s", frame_info.c_str());

			std::string frame_spacing_info = animator_pair.first + " Frame Spacing info: " + std::to_string(animator->current_frame_spacing) + " / " + std::to_string(animator->frame_spacing);
			ImGui::Text("%s", frame_spacing_info.c_str());

			std::string interp_info = animator_pair.first + " Interpolation info: " + std::to_string(animator->animation_info.interp_val) +
			                         " / 1.0";
			ImGui::Text("%s", interp_info.c_str());

			std::string stop_anim = animator_pair.first + ": Stop anim";
			ImGui::Checkbox(stop_anim.c_str(), &animator->stop);
			if (animator->stop)
			{
				std::string frame_index_label_name = animator_pair.first + ": Frame index";
				ImGui::SliderInt(frame_index_label_name.c_str(), &animator->animation_info.current_frame, 1, animator->animation_info.frame_count);
			}
		}
	}

	void R_Cascades_Info()
	{
		// ImGui::Begin("Radiance Output Info");
		//
		// ImVec2 viewport_size = ImGui::GetContentRegionAvail();
		//
		// std::vector<image_view*> cascades = flat_renderer->cascades_attachments_images_views;
		//
		// for (int i = 0; i < cascades.size(); ++i)
		// {
		// 	std::string image_name = "cascade_" + std::to_string(i);
		// 	AddImage(imageName ,cascades[i], viewportSize);
		// }
		// std::vector<image_view*> painting_layers = flat_renderer->painting_layers;
		//
		// ImGui::End();
		//
		ImGui::SeparatorText("Cascades Configs");
		static int probe_size_px = flat_renderer->cascades_info.probe_size_px;
		if (ImGui::SliderInt("Probe Size in Px", &probe_size_px, 2, 1024,
		                     "%d", ImGuiSliderFlags_Logarithmic))
		{
			flat_renderer->cascades_info.probe_size_px = probe_size_px;
		}
		static int interval_count = flat_renderer->cascades_info.interval_count;
		if (ImGui::SliderInt("Interval Count", &interval_count, 1, 16))
		{
			flat_renderer->cascades_info.interval_count = interval_count;
		}

		static int base_interval_length = flat_renderer->cascades_info.base_interval_length;
		if (ImGui::SliderInt("Base Interval Length", &base_interval_length, 1, 1000,
		                     "%d", ImGuiSliderFlags_Logarithmic))
		{
			flat_renderer->cascades_info.base_interval_length = base_interval_length;
		}

		ImGui::SeparatorText("Light Configs");
		static float light_dir[3] = {0.0, 1.0, 0.0};
		if (ImGui::SliderFloat3("Light Dir", light_dir, 0.0, 1.0))
		{
			flat_renderer->light.pos = glm::make_vec3(light_dir);
		}
		static float light_col[3] = {0.0, 0.0, 1.0};
		if (ImGui::ColorEdit3("Light Col", light_col))
		{
			flat_renderer->light.col = glm::make_vec3(light_col);
		}
		static float intensity = flat_renderer->light.intensity;
		if (ImGui::SliderFloat("Light Intensity", &intensity, 0.0, 1.0,
		                       "%.3f", ImGuiSliderFlags_Logarithmic))
		{
			flat_renderer->light.intensity = intensity;
		}
		ImGui::SeparatorText("Texture Configs");
		static int radiance_pow = flat_renderer->r_configs.radiance_pow;
		if (ImGui::SliderInt("Radiance Pow", &radiance_pow, 1, 24))
		{
			flat_renderer->r_configs.radiance_pow = radiance_pow;
		}
		static int normal_map_pow = flat_renderer->r_configs.normal_map_pow;
		if (ImGui::SliderInt("Normal Map Pow", &normal_map_pow, 1, 24))
		{
			flat_renderer->r_configs.normal_map_pow = normal_map_pow;
		}
		static int specular_pow = flat_renderer->r_configs.specular_pow;
		if (ImGui::SliderInt("SpecularPow Pow", &specular_pow, 1, 24))
		{
			flat_renderer->r_configs.specular_pow = specular_pow;
		}
		static int roughness_pow = flat_renderer->r_configs.roughness_pow;
		if (ImGui::SliderInt("Roughness Pow", &roughness_pow, 1, 24))
		{
			flat_renderer->r_configs.roughness_pow = roughness_pow;
		}

		ImGui::SeparatorText("Background Material");
		static int material_selected = flat_renderer->material_index_selected;
		if (ImGui::SliderInt("Material Selected", &material_selected, 0, flat_renderer->background_materials.size() - 1))
		{
			flat_renderer->material_index_selected = material_selected;
		}
		Display_Material(flat_renderer->background_materials.at(flat_renderer->material_index_selected));

		Painting_Info();

		Animator_Info();
	}

	void Gs_Renderer_Info()
	{
		if (!gs_renderer)
			return;

		ImGui::SeparatorText("Gaussian Info");
		int gaussian_count = gs_renderer->gaussians.pos.size();
		ImGui::Text("Gaussian Count: %d", gaussian_count);
		int draw_count = gs_renderer->indexed_cmds.size();
		ImGui::Text("Indirect Draw Count: %d", draw_count);

		ImGui::SeparatorText("GS Configs");

		// Bind to GSConfigsPc fields
		ImGui::SliderFloat("Global Scale", &gs_renderer->gs_configs_pc.scale_mod, 0.01f, 10.0f,
		                       "%.3f", ImGuiSliderFlags_Logarithmic);

		// static const char* renderModes[] = {"Default", "Debug Ellipsoids", "BBox Only"};
		// ImGui::Combo("Render Mode", &gs_renderer->gs_configs_pc.renderMode, renderModes, IM_ARRAYSIZE(renderModes));

		ImGui::SeparatorText("Camera Info");
		imgui_renderer_ui::Camera_Speed_Slider(gs_renderer->camera);

		const auto &cam = gs_renderer->camera;
		ImGui::Text("Position: (%.2f, %.2f, %.2f)", cam.position.x, cam.position.y, cam.position.z);
		ImGui::Text("Forward: (%.2f, %.2f, %.2f)", cam.forward.x, cam.forward.y, cam.forward.z);

		if (ImGui::Button("Update Sort"))
		{
			gs_renderer->Re_Sort();
		}
	}

	void Add_Image(std::string name, engine::Image_View *image_view_handle)
	{
		if (name == "default_storage" || name == "default_tex")
		{
			return;
		}
		engine::Sampler       *sampler    = Resources_Manager::Get_Instance()->shipper_sampler;
		Layout_Patterns last_layout = image_view_handle->image_metadata->current_layout;
		layout_patterns_to_recover.push_back(last_layout);
		image_views_to_recover.push_back(image_view_handle);

		if (dsets_arrays->indexes.contains(name))
		{
			Transition_Image(image_view_handle->image_metadata, last_layout, image_view_handle->Get_Subresource_Range(),
			                *curr_command_buffer);
			return;
		}
		dsets_arrays->Add_Set(name);
		engine::Descriptor_Writer_Builder writer_builder;
		writer_builder.Add_Write_Image(0, image_view_handle, sampler->sampler_handle.get(), vk::ImageLayout::eShaderReadOnlyOptimal, vk::DescriptorType::eCombinedImageSampler);
		writer_builder.Update_Set(core->logical_device.get(), dsets_arrays->Get_Dset_By_Name(name));
	}
	void Display_Material(rendering::Material *mat)
	{
		ui::Texture_Viewer texture_viewer_base_col;
		texture_viewer_base_col.Add_Property(ui::Drag);
		texture_viewer_base_col.Add_Property(ui::Drop);
		for (auto &texture : mat->textures_ref)
		{
			if (texture.second == nullptr)
			{
				continue;
			}
			std::string name = mat->textures_strings.at(texture.first);
			Add_Image(texture.second->name, texture.second);
			engine::Image_View *image_view_ref = texture_viewer_base_col.Display_Texture(name, texture.second, (ImTextureID) dsets_arrays->Get_Dset_By_Name(texture.second->name), {50, 50});
			if (image_view_ref->name != texture.second->name)
			{
				texture.second = image_view_ref;
			}
		}
	}
	void Add_All_Images()
	{
		for (auto &image : render_graph->resources_manager->image_views)
		{
			Add_Image(image->name, image.get());
		}
		for (auto &image : render_graph->resources_manager->storage_imgs_views)
		{
			Add_Image(image->name, image.get());
		}
		for (auto &image : render_graph->resources_manager->image_shippers)
		{
			Add_Image(image->image_view_handle->name, image->image_view_handle.get());
		}
	}
	// Called after the frame's GPU work has completed, before the next CPU updates.
	void Capture_Buffer_Inspector()
	{
		if (!buffer_inspection_requested)
			return;
		buffer_inspection_requested = false;
		buffer_inspection_bytes.clear();
		buffer_inspection_error.clear();
		buffer_inspection_last_capture = ImGui::GetTime();
		try
		{
			auto* resources = render_graph->resources_manager;
			const auto entries = resources->Get_Inspectable_Buffers();
			const auto selected = std::find_if(entries.begin(), entries.end(), [this](const auto& entry) {
				return entry.key == buffer_inspection_key;
			});
			if (selected == entries.end())
				throw std::runtime_error("The selected buffer is no longer available.");
			const auto& source = *selected->buffer;
			buffer_inspection_source = source.buffer_handle.get();
			buffer_inspection_source_size = source.device_size;
			if (buffer_inspection_offset >= source.device_size)
				buffer_inspection_offset = 0;
			buffer_inspection_snapshot_offset = buffer_inspection_offset;
			const auto size = std::min<vk::DeviceSize>(buffer_inspection_page_size,
			                                          source.device_size - buffer_inspection_offset);

			// Buffers are exclusive: use the last Vulkan queue that bound the resource.
			// Staging uploads and vertex/index buffers use the graphics queue.
			std::string queue_name = "Graphics";
			for (const auto& batch : render_graph->sorted_queue_batches)
			{
				if (batch.queue_name == "CUDA")
					continue;
				for (const auto* node : batch.sorted_nodes)
				{
					if (!node || !node->active || !node->gpu_pipeline_ref || !node->gpu_pipeline_ref->desc_cache)
						continue;
					for (const auto& [binding, buffer] : node->gpu_pipeline_ref->desc_cache->buffers_resources)
					{
						if (buffer == &source)
							queue_name = batch.queue_name;
					}
				}
			}
			buffer_inspection_bytes = resources->Read_Buffer(source, buffer_inspection_offset, size, queue_name);
		}
		catch (const std::exception& error)
		{
			buffer_inspection_error = error.what();
		}
	}

	void Display_Buffer_Contents()
	{
		const char* formats[] = {"Hex / ASCII", "uint8", "uint16", "uint32", "int32", "float32", "float64"};
		ImGui::SetNextItemWidth(150.0f);
		ImGui::Combo("View as", &buffer_inspection_format, formats, IM_ARRAYSIZE(formats));
		const size_t element_sizes[] = {1, 1, 2, 4, 4, 4, 8};
		const size_t element_size = element_sizes[buffer_inspection_format];
		const bool hex = buffer_inspection_format == 0;
		const size_t row_size = hex ? 16 : element_size * 4;
		const int row_count = static_cast<int>((buffer_inspection_bytes.size() + row_size - 1) / row_size);
		if (!ImGui::BeginTable("##buffer_data", hex ? 3 : 5,
		                      ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV |
		                          ImGuiTableFlags_ScrollY | ImGuiTableFlags_ScrollX |
		                          ImGuiTableFlags_SizingFixedFit,
		                      ImVec2(0.0f, std::max(150.0f, ImGui::GetContentRegionAvail().y))))
			return;
		ImGui::TableSetupScrollFreeze(1, 1);
		ImGui::TableSetupColumn("Byte offset");
		if (hex)
		{
			ImGui::TableSetupColumn("Hex");
			ImGui::TableSetupColumn("ASCII");
		}
		else
		{
			ImGui::TableSetupColumn("[0]");
			ImGui::TableSetupColumn("[1]");
			ImGui::TableSetupColumn("[2]");
			ImGui::TableSetupColumn("[3]");
		}
		ImGui::TableHeadersRow();
		ImGuiListClipper clipper;
		clipper.Begin(row_count);
		while (clipper.Step())
		{
			for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; ++row)
			{
				const size_t start = static_cast<size_t>(row) * row_size;
				ImGui::TableNextRow();
				ImGui::TableNextColumn();
				ImGui::Text("%llu", static_cast<unsigned long long>(buffer_inspection_snapshot_offset + start));
				if (hex)
				{
					char hex_text[49] = {};
					char ascii[17] = {};
					const size_t count = std::min<size_t>(16, buffer_inspection_bytes.size() - start);
					for (size_t i = 0; i < count; ++i)
					{
						const uint8_t byte = buffer_inspection_bytes[start + i];
						std::snprintf(hex_text + i * 3, 4, "%02X ", static_cast<unsigned>(byte));
						ascii[i] = byte >= 32 && byte < 127 ? static_cast<char>(byte) : '.';
					}
					ImGui::TableNextColumn();
					ImGui::TextUnformatted(hex_text);
					ImGui::TableNextColumn();
					ImGui::TextUnformatted(ascii);
					continue;
				}
				for (size_t column = 0; column < 4; ++column)
				{
					ImGui::TableNextColumn();
					const size_t index = start + column * element_size;
					if (index + element_size > buffer_inspection_bytes.size())
					{
						ImGui::TextDisabled("--");
						continue;
					}
					const uint8_t* data = buffer_inspection_bytes.data() + index;
					// memcpy permits arbitrary byte offsets without unaligned typed loads.
					switch (buffer_inspection_format)
					{
						case 1: ImGui::Text("%u", static_cast<unsigned>(*data)); break;
						case 2: { uint16_t value; std::memcpy(&value, data, sizeof(value)); ImGui::Text("%u", static_cast<unsigned>(value)); break; }
						case 3: { uint32_t value; std::memcpy(&value, data, sizeof(value)); ImGui::Text("%u", value); break; }
						case 4: { int32_t value; std::memcpy(&value, data, sizeof(value)); ImGui::Text("%d", value); break; }
						case 5: { float value; std::memcpy(&value, data, sizeof(value)); ImGui::Text("%.9g", static_cast<double>(value)); break; }
						case 6: { double value; std::memcpy(&value, data, sizeof(value)); ImGui::Text("%.17g", value); break; }
					}
				}
			}
		}
		ImGui::EndTable();
	}

	void Display_All_Buffers()
	{
		const auto entries = render_graph->resources_manager->Get_Inspectable_Buffers();
		buffer_inspection_filter.Draw("Filter buffers", -1.0f);
		ImGui::TextDisabled("%zu buffers (including staged device and upload allocations)", entries.size());
		if (entries.empty())
		{
			buffer_inspection_bytes.clear();
			buffer_inspection_key.clear();
			ImGui::TextDisabled("No engine buffers are available.");
			return;
		}
		bool selection_changed = false;
		// Discard NaN weights saved by the old proportional layout.
		if (ImGui::BeginTable("##engine_buffers_v2", 3,
		                      ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable |
		                          ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingStretchSame,
		                      ImVec2(0.0f, 180.0f)))
		{
			ImGui::TableSetupScrollFreeze(0, 1);
			ImGui::TableSetupColumn("Buffer", ImGuiTableColumnFlags_WidthStretch, 2.0f);
			ImGui::TableSetupColumn("Allocation", ImGuiTableColumnFlags_WidthStretch, 1.0f);
			ImGui::TableSetupColumn("Bytes", ImGuiTableColumnFlags_WidthStretch, 1.0f);
			ImGui::TableHeadersRow();
			for (const auto& entry : entries)
			{
				if (!buffer_inspection_filter.PassFilter(entry.name.c_str()))
					continue;
				ImGui::PushID(entry.key.c_str());
				ImGui::TableNextRow();
				ImGui::TableNextColumn();
				if (ImGui::Selectable(entry.name.c_str(), entry.key == buffer_inspection_key,
				                      ImGuiSelectableFlags_SpanAllColumns))
				{
					selection_changed = entry.key != buffer_inspection_key;
					buffer_inspection_key = entry.key;
				}
				ImGui::TableNextColumn();
				ImGui::TextUnformatted(entry.kind);
				ImGui::TableNextColumn();
				ImGui::Text("%llu", static_cast<unsigned long long>(entry.buffer->device_size));
				ImGui::PopID();
			}
			ImGui::EndTable();
		}
		const auto selected = std::find_if(entries.begin(), entries.end(), [this](const auto& entry) {
			return entry.key == buffer_inspection_key;
		});
		if (selected == entries.end())
		{
			buffer_inspection_bytes.clear();
			ImGui::TextDisabled("Select a buffer to inspect its contents.");
			return;
		}
		const auto& source = *selected->buffer;
		const bool source_changed = selection_changed || buffer_inspection_source != source.buffer_handle.get() ||
		                            buffer_inspection_source_size != source.device_size;
		if (source_changed)
		{
			buffer_inspection_offset = 0;
			buffer_inspection_source = source.buffer_handle.get();
			buffer_inspection_source_size = source.device_size;
		}
		ImGui::SeparatorText(selected->name.c_str());
		ImGui::Text("Size: %llu bytes   Stride: %llu   Elements: %llu",
		            static_cast<unsigned long long>(source.device_size),
		            static_cast<unsigned long long>(source.stride),
		            static_cast<unsigned long long>(source.stride ? source.device_size / source.stride : 0));
		ImGui::TextWrapped("Usage: %s", vk::to_string(source.usage_flags).c_str());
		ImGui::TextWrapped("Memory: %s", vk::to_string(source.mem_property_flags).c_str());
		ImGui::Checkbox("Live refresh", &buffer_inspection_live);
		ImGui::SameLine();
		bool refresh = ImGui::Button("Refresh snapshot") || source_changed;
		const uint64_t old_offset = buffer_inspection_offset;
		ImGui::SetNextItemWidth(155.0f);
		ImGui::InputScalar("Byte offset", ImGuiDataType_U64, &buffer_inspection_offset);
		const uint64_t last_offset = source.device_size ? source.device_size - 1 : 0;
		buffer_inspection_offset = std::min(buffer_inspection_offset, last_offset);
		ImGui::BeginDisabled(buffer_inspection_offset == 0);
		if (ImGui::Button("Previous 4 KiB"))
			buffer_inspection_offset -= std::min(buffer_inspection_offset, buffer_inspection_page_size);
		ImGui::EndDisabled();
		ImGui::SameLine();
		ImGui::BeginDisabled(source.device_size - buffer_inspection_offset <= buffer_inspection_page_size);
		if (ImGui::Button("Next 4 KiB"))
			buffer_inspection_offset += buffer_inspection_page_size;
		ImGui::EndDisabled();
		if (source_changed || old_offset != buffer_inspection_offset)
		{
			buffer_inspection_bytes.clear();
			buffer_inspection_error.clear();
			refresh = true;
		}
		if (refresh || (buffer_inspection_live && ImGui::GetTime() - buffer_inspection_last_capture >= 0.25))
			buffer_inspection_requested = true;
		if (!buffer_inspection_error.empty())
			ImGui::TextWrapped("Readback failed: %s", buffer_inspection_error.c_str());
		if (buffer_inspection_bytes.empty())
		{
			ImGui::TextDisabled(source.device_size ? "Waiting for a completed frame snapshot..." : "Buffer is empty.");
			return;
		}
		ImGui::TextDisabled("Snapshot: bytes %llu - %llu (%.1f s ago)",
		                    static_cast<unsigned long long>(buffer_inspection_snapshot_offset),
		                    static_cast<unsigned long long>(buffer_inspection_snapshot_offset + buffer_inspection_bytes.size() - 1),
		                    ImGui::GetTime() - buffer_inspection_last_capture);
		Display_Buffer_Contents();
	}

	void Display_All_Textures()
	{
		Add_All_Images();
		static char text_buff[256] = "";
		ImGui::SetNextItemWidth(-1.0f);
		ImGui::InputTextWithHint("##texture_filter", "Filter textures by name...", text_buff, 256);
		std::string input(text_buff);

		std::vector<engine::Image_View *> visible_images;
		for (auto &image : render_graph->resources_manager->image_views)
		{
			if (!input.empty() && image->name.find(input) == std::string::npos)
			{
				continue;
			}
			visible_images.push_back(image.get());
		}
		for (auto &image : render_graph->resources_manager->storage_imgs_views)
		{
			if (image->name == "default_storage")
			{
				continue;
			}
			if (!input.empty() && image->name.find(input) == std::string::npos)
			{
				continue;
			}
			visible_images.push_back(image.get());
		}
		for (auto &image : render_graph->resources_manager->image_shippers)
		{
			if (image->image_view_handle->name == "default_tex")
			{
				continue;
			}
			if (!input.empty() && image->image_view_handle->name.find(input) == std::string::npos)
			{
				continue;
			}
			visible_images.push_back(image->image_view_handle.get());
		}

		ImGui::TextDisabled("%d texture%s visible", static_cast<int>(visible_images.size()),
		                    visible_images.size() == 1 ? "" : "s");
		ImGui::Spacing();

		if (visible_images.empty())
		{
			ImGui::TextDisabled("No textures match the current filter.");
			return;
		}

		const float available_width   = ImGui::GetContentRegionAvail().x;
		const float minimum_card_width = 190.0f;
		const float column_spacing    = ImGui::GetStyle().ItemSpacing.x;
		const int   column_count      = std::max(1, static_cast<int>((available_width + column_spacing) /
		                                                            (minimum_card_width + column_spacing)));
		const float card_width        = (available_width - column_spacing * static_cast<float>(column_count - 1)) /
		                        static_cast<float>(column_count);
		const float preview_size = std::min(220.0f, std::max(96.0f, card_width - 24.0f));

		if (ImGui::BeginTable("texture_card_grid", column_count,
		                      ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoSavedSettings))
		{
			for (engine::Image_View *image_view_handle : visible_images)
			{
				ImGui::TableNextColumn();
				ImGui::PushID(image_view_handle);
				ImGui::PushStyleColor(ImGuiCol_ChildBg, imgui_renderer_ui::Raised_Surface_Color());
				if (ImGui::BeginChild("##texture_card", ImVec2(0.0f, preview_size + 68.0f),
				                      ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar))
				{
					ImGui::PushFont(fonts.strong);
					ImGui::TextUnformatted(image_view_handle->name.c_str());
					ImGui::PopFont();
					if (ImGui::IsItemHovered())
					{
						ImGui::SetTooltip("%s", image_view_handle->name.c_str());
					}

					const glm::uvec2 dimensions = image_view_handle->image_metadata->Get_Image_Size();
					ImGui::TextDisabled("%u x %u", dimensions.x, dimensions.y);
					const float preview_offset = std::max(0.0f, (ImGui::GetContentRegionAvail().x - preview_size) * 0.5f);
					ImGui::SetCursorPosX(ImGui::GetCursorPosX() + preview_offset);
					ImGui::Image(
					    (ImTextureID) dsets_arrays->Get_Dset_By_Name(image_view_handle->name),
					    ImVec2(preview_size, preview_size), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
					if (ImGui::IsItemHovered())
					{
						ImGui::SetTooltip("%s\n%u x %u", image_view_handle->name.c_str(), dimensions.x, dimensions.y);
					}
				}
				ImGui::EndChild();
				ImGui::PopStyleColor();
				ImGui::PopID();
			}
			ImGui::EndTable();
		}
	}
	void Destroy()
	{
		if (m_context)
		{
			ed::DestroyEditor(m_context);
			m_context = nullptr;
		}
		ImGui_ImplVulkan_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
	}

	static constexpr uint64_t buffer_inspection_page_size = 4096;
	ImGuiTextFilter buffer_inspection_filter;
	std::string buffer_inspection_key;
	std::string buffer_inspection_error;
	std::vector<uint8_t> buffer_inspection_bytes;
	vk::Buffer buffer_inspection_source;
	vk::DeviceSize buffer_inspection_source_size = 0;
	uint64_t buffer_inspection_offset = 0;
	uint64_t buffer_inspection_snapshot_offset = 0;
	double buffer_inspection_last_capture = -1.0;
	int buffer_inspection_format = 0;
	bool buffer_inspection_live = true;
	bool buffer_inspection_requested = false;

	vk::CommandBuffer  *curr_command_buffer = nullptr;
	Dynamic_Render_Pass   dynamic_render_pass;
	::Window_Provider     *window_provider;
	engine::Descriptor_Allocator descriptor_allocator;
	VkFormat            imgui_swapchain_format = VK_FORMAT_UNDEFINED;
	engine::Core               *core;
	engine::Render_Graph        *render_graph;

	std::map<std::string, std::unique_ptr<Base_Renderer>> *renderers       = nullptr;
	rendering::Cluster_Renderer                                      *cluster_renderer = nullptr;
	rendering::Flat_Renderer                                         *flat_renderer    = nullptr;
	rendering::Gs_Renderer                                           *gs_renderer      = nullptr;
	rendering::Cfd_Renderer                                          *cfd_renderer     = nullptr;
	bool                                                  lattice_config_initialized = false;
	ImGuiUtils::ProfilersWindow                           profilers_window{};
	ui::Rg_Node_Editor                                     node_editor;
	imgui_renderer_ui::Fonts                                fonts{};
	bool                                                  scene_viewport_valid   = false;
	bool                                                  scene_viewport_hovered = false;
	ImVec2                                                scene_viewport_min{};
	ImVec2                                                scene_viewport_max{};
	bool                                                  voxel_gizmo_visible = true;
	Voxel_Gizmo_Mode                                      voxel_gizmo_mode = Voxel_Gizmo_Mode::Move;
	Voxel_Gizmo_Drag                                      voxel_gizmo_drag{};
	glm::vec2                                             pretty_smoke_last_mouse_position{};
	glm::vec4                                             pretty_smoke_last_color{0.15f, 0.05f, 0.25f, 1.0f};
	bool                                                  pretty_smoke_stroke_active    = false;
	float                                                 pretty_smoke_base_color[3]    = {0.34f, 0.08f, 0.90f};
	float                                                 pretty_smoke_opacity         = 0.30f;
	float                                                 pretty_smoke_color_spread     = 0.10f;
	float                                                 pretty_smoke_flow_strength    = 0.20f;
	float                                                 pretty_smoke_trail_smoothness = 0.74f;
	float                                                 pretty_smoke_turbulence      = 0.18f;
	int                                                   pretty_smoke_brush_radius     = 18;
	int                                                   pretty_smoke_preset          = 0;

	std::unique_ptr<Imgui_Dsets_Array> dsets_arrays;
	std::vector<Layout_Patterns>      layout_patterns_to_recover;
	std::vector<engine::Image_View *>         image_views_to_recover;

	std::vector<glm::vec4> image_pixels = {};
	std::vector<int>       solid_mask   = {};
	int                    width, height, channels;
	struct Emitter
	{
		glm::vec4 color;
		glm::vec2 velocity;
		int       radius;
		int       x_pos;
		int       y_pos;
	};
	Animator_2d color_animator;
	std::vector<Emitter> emitters;
};
inline void Imgui_Renderer::Display_Render_Graph_Dag()
{
	ImGui::SeparatorText("Render Graph DAG");

	std::vector<engine::Render_Graph_Node *> graph_nodes = render_graph->sorted_by_dep_nodes;
	if (graph_nodes.empty())
	{
		graph_nodes = render_graph->sequential_render_nodes;
	}
	if (graph_nodes.empty())
	{
		ImGui::Text("No render graph nodes");
		return;
	}

	static std::string selected_node_name;

	std::map<std::string, engine::Render_Graph_Node *> node_by_name;
	std::map<std::string, int>               level_by_name;
	std::map<std::string, int>               incoming_count_by_name;
	std::map<std::string, int>               outgoing_count_by_name;
	int                                      active_node_count        = 0;
	int                                      edge_count              = 0;
	int                                      missing_dependency_count = 0;
	for (auto *node : graph_nodes)
	{
		if (!node)
		{
			continue;
		}
		node_by_name[node->pass_name]          = node;
		level_by_name[node->pass_name]         = 0;
		incoming_count_by_name[node->pass_name] = 0;
		outgoing_count_by_name[node->pass_name] = 0;
		if (node->active)
		{
			active_node_count++;
		}
	}

	for (auto *node : graph_nodes)
	{
		if (!node)
		{
			continue;
		}
		incoming_count_by_name[node->pass_name] = static_cast<int>(node->dependencies.size());
		edge_count += static_cast<int>(node->dependencies.size());
		for (const auto &dependency : node->dependencies)
		{
			if (outgoing_count_by_name.contains(dependency))
			{
				outgoing_count_by_name.at(dependency)++;
			}
			else
			{
				missing_dependency_count++;
			}
		}
	}

	if (selected_node_name.empty() || !node_by_name.contains(selected_node_name))
	{
		selected_node_name = graph_nodes.front() ? graph_nodes.front()->pass_name : "";
	}

	ImGui::Text("Nodes: %d | Active: %d | Edges: %d | Queue batches: %d | Missing deps: %d",
	            static_cast<int>(node_by_name.size()),
	            active_node_count,
	            edge_count,
	            static_cast<int>(render_graph->sorted_queue_batches.size()),
	            missing_dependency_count);

	int max_level = 0;
	for (auto *node : graph_nodes)
	{
		if (!node)
		{
			continue;
		}
		int node_level = 0;
		for (const auto &dependency : node->dependencies)
		{
			if (level_by_name.contains(dependency))
			{
				node_level = std::max(node_level, level_by_name.at(dependency) + 1);
			}
		}
		level_by_name[node->pass_name] = node_level;
		max_level                    = std::max(max_level, node_level);
	}

	std::vector<std::vector<engine::Render_Graph_Node *>> nodes_by_level(max_level + 1);
	for (auto *node : graph_nodes)
	{
		if (!node)
		{
			continue;
		}
		nodes_by_level[level_by_name.at(node->pass_name)].push_back(node);
	}

	int max_rows = 1;
	for (const auto &level_nodes : nodes_by_level)
	{
		max_rows = std::max(max_rows, static_cast<int>(level_nodes.size()));
	}

	const ImVec2 node_size(220.0f, 66.0f);
	const float  level_gap = 100.0f;
	const float  row_gap   = 28.0f;
	const ImVec2 padding(24.0f, 24.0f);
	const ImVec2 canvas_size(
	    padding.x * 2.0f + (max_level + 1) * node_size.x + max_level * level_gap,
	    padding.y * 2.0f + max_rows * node_size.y + std::max(0, max_rows - 1) * row_gap);

	ImGui::BeginChild("render_graph_dag_canvas", ImVec2(0.0f, 420.0f), true, ImGuiWindowFlags_HorizontalScrollbar);
	ImDrawList *draw_list = ImGui::GetWindowDrawList();
	ImVec2      origin   = ImGui::GetCursorScreenPos();

	std::map<std::string, ImVec2> node_min_by_name;
	std::map<std::string, ImVec2> node_max_by_name;
	for (int level = 0; level < nodes_by_level.size(); ++level)
	{
		const auto &level_nodes  = nodes_by_level[level];
		float       level_height = level_nodes.size() * node_size.y + std::max(0, static_cast<int>(level_nodes.size()) - 1) * row_gap;
		float       y_offset     = std::max(0.0f, (canvas_size.y - padding.y * 2.0f - level_height) * 0.5f);
		for (int row = 0; row < level_nodes.size(); ++row)
		{
			engine::Render_Graph_Node *node = level_nodes[row];
			ImVec2           min_pos(
                origin.x + padding.x + level * (node_size.x + level_gap),
                origin.y + padding.y + y_offset + row * (node_size.y + row_gap));
			ImVec2 max_pos(min_pos.x + node_size.x, min_pos.y + node_size.y);
			node_min_by_name[node->pass_name] = min_pos;
			node_max_by_name[node->pass_name] = max_pos;
		}
	}

	const ImU32 edge_color       = ImGui::GetColorU32(ImGuiCol_TextDisabled, 0.60f);
	const ImU32 edge_arrow_color = ImGui::GetColorU32(ImGuiCol_TextDisabled);
	for (auto *node : graph_nodes)
	{
		if (!node || !node_min_by_name.contains(node->pass_name))
		{
			continue;
		}
		for (const auto &dependency : node->dependencies)
		{
			if (!node_max_by_name.contains(dependency))
			{
				continue;
			}
			ImVec2 src(node_max_by_name.at(dependency).x, (node_min_by_name.at(dependency).y + node_max_by_name.at(dependency).y) * 0.5f);
			ImVec2 dst(node_min_by_name.at(node->pass_name).x, (node_min_by_name.at(node->pass_name).y + node_max_by_name.at(node->pass_name).y) * 0.5f);
			float  mid_x = (src.x + dst.x) * 0.5f;
			draw_list->AddBezierCubic(src, ImVec2(mid_x, src.y), ImVec2(mid_x, dst.y), dst, edge_color, 2.0f);
			draw_list->AddTriangleFilled(
			    ImVec2(dst.x, dst.y),
			    ImVec2(dst.x - 8.0f, dst.y - 5.0f),
			    ImVec2(dst.x - 8.0f, dst.y + 5.0f),
			    edge_arrow_color);
		}
	}

	const ImU32 active_fill           = ImGui::GetColorU32(ImGuiCol_FrameBg);
	const ImU32 inactive_fill         = ImGui::GetColorU32(ImGuiCol_ChildBg);
	const ImU32 selected_fill         = ImGui::GetColorU32(ImGuiCol_Header);
	const ImU32 warning_fill          = IM_COL32(39, 23, 10, 255);
	const ImU32 border_color          = ImGui::GetColorU32(ImGuiCol_Border);
	const ImU32 selected_border_color = ImGui::GetColorU32(ImGuiCol_TabSelectedOverline);
	const ImU32 warning_color         = IM_COL32(224, 130, 63, 255);
	const ImU32 text_color            = ImGui::GetColorU32(ImGuiCol_Text);
	const ImU32 muted_color           = ImGui::GetColorU32(ImGuiCol_TextDisabled);
	for (auto *node : graph_nodes)
	{
		if (!node || !node_min_by_name.contains(node->pass_name))
		{
			continue;
		}
		ImVec2 min_pos               = node_min_by_name.at(node->pass_name);
		ImVec2 max_pos               = node_max_by_name.at(node->pass_name);
		bool   has_missing_dependency = false;
		for (const auto &dependency : node->dependencies)
		{
			if (!node_by_name.contains(dependency))
			{
				has_missing_dependency = true;
				break;
			}
		}
		bool  selected  = selected_node_name == node->pass_name;
		ImU32 fill_color = has_missing_dependency ? warning_fill : (selected ? selected_fill : (node->active ? active_fill : inactive_fill));
		draw_list->AddRectFilled(min_pos, max_pos, fill_color);
		draw_list->AddRect(min_pos, max_pos, selected ? selected_border_color : (has_missing_dependency ? warning_color : border_color), 0.0f, 0, selected ? 2.0f : 1.0f);
		draw_list->AddText(ImVec2(min_pos.x + 10.0f, min_pos.y + 7.0f), text_color, node->pass_name.c_str());
		std::string node_meta = node->worker_queue_name + (node->active ? " | active" : " | inactive");
		draw_list->AddText(ImVec2(min_pos.x + 10.0f, min_pos.y + 24.0f), muted_color, node_meta.c_str());
		std::string edge_meta = "in " + std::to_string(incoming_count_by_name[node->pass_name]) +
		                       " | out " + std::to_string(outgoing_count_by_name[node->pass_name]);
		draw_list->AddText(ImVec2(min_pos.x + 10.0f, min_pos.y + 43.0f), has_missing_dependency ? warning_color : muted_color, edge_meta.c_str());

		ImGui::SetCursorScreenPos(min_pos);
		ImGui::PushID(node->pass_name.c_str());
		if (ImGui::InvisibleButton("dag_node_hitbox", node_size))
		{
			selected_node_name = node->pass_name;
		}
		if (ImGui::IsItemHovered())
		{
			ImGui::BeginTooltip();
			ImGui::Text("%s", node->pass_name.c_str());
			ImGui::Text("Queue: %s", node->worker_queue_name.c_str());
			ImGui::Text("Dependencies: %d", static_cast<int>(node->dependencies.size()));
			ImGui::Text("Dependents: %d", outgoing_count_by_name[node->pass_name]);
			ImGui::Text("Shader node: %s", node->gpu_pipeline_ref ? node->gpu_pipeline_ref->name.c_str() : "null");
			ImGui::EndTooltip();
		}
		ImGui::PopID();
	}

	ImGui::SetCursorScreenPos(origin);
	ImGui::Dummy(canvas_size);
	ImGui::EndChild();

	if (!selected_node_name.empty() && node_by_name.contains(selected_node_name))
	{
		engine::Render_Graph_Node *selected_node = node_by_name.at(selected_node_name);
		engine::Gpu_Pipeline     *shader_node   = selected_node->gpu_pipeline_ref;

		ImGui::SeparatorText("Selected Node");
		if (ImGui::BeginTable("selected_render_graph_node", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable))
		{
			ImGui::TableSetupColumn("Field");
			ImGui::TableSetupColumn("Value");
			ImGui::TableHeadersRow();

			auto add_row = [](const char *name, const std::string &value) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::TextUnformatted(name);
				ImGui::TableSetColumnIndex(1);
				ImGui::TextWrapped("%s", value.c_str());
			};

			auto pipeline_name = [](vk::PipelineBindPoint bind_point) {
				switch (bind_point)
				{
					case vk::PipelineBindPoint::eGraphics:
						return "Graphics";
					case vk::PipelineBindPoint::eCompute:
						return "Compute";
					default:
						return "Unknown";
				}
			};

			auto image_map_names = [](const std::unordered_map<std::string, engine::Image_View *> &images) {
				std::string names;
				for (const auto &image : images)
				{
					if (!names.empty())
					{
						names += ", ";
					}
					names += image.first;
					if (image.second)
					{
						names += " -> ";
						names += image.second->name;
					}
					else
					{
						names += " -> null";
					}
				}
				return names.empty() ? std::string("none") : names;
			};

			auto buffer_names = [](const std::unordered_map<std::string, Buffer_Key> &buffers) {
				std::string names;
				for (const auto &buffer : buffers)
				{
					if (!names.empty())
					{
						names += ", ";
					}
					names += buffer.first;
					if (!buffer.second.name.empty() && buffer.second.name != buffer.first)
					{
						names += " -> ";
						names += buffer.second.name;
					}
				}
				return names.empty() ? std::string("none") : names;
			};

			add_row("Pass", selected_node->pass_name);
			add_row("Queue", selected_node->worker_queue_name);
			add_row("State", selected_node->active ? "active" : "inactive");
			add_row("Level", std::to_string(level_by_name[selected_node->pass_name]));
			add_row("Dependencies", std::to_string(selected_node->dependencies.size()));
			add_row("Dependents", std::to_string(outgoing_count_by_name[selected_node->pass_name]));
			add_row("Shader node", shader_node ? shader_node->name : "null");
			add_row("Pipeline", shader_node ? pipeline_name(shader_node->pipeline_type) : "n/a");
			add_row("Push constant bytes", shader_node ? std::to_string(shader_node->push_constant_size) : "n/a");
			add_row("Color attachments", shader_node ? std::to_string(shader_node->out_col_attachments_bindings.size()) : "n/a");
			add_row("Depth attachment", shader_node ? (shader_node->depth_attachment.format == vk::Format::eUndefined ? "none" : "present") : "n/a");
			add_row("Framebuffer", std::to_string(selected_node->Get_Frame_Buffer_Size().x) + " x " + std::to_string(selected_node->Get_Frame_Buffer_Size().y));
			add_row("Attachment outputs", std::to_string(selected_node->Get_Image_Attachment_Outputs().size()));
			add_row("Attachment names", std::to_string(selected_node->Get_Image_Attachment_Names().size()));
			add_row("Depth image", selected_node->Get_Depth_Image() ? selected_node->Get_Depth_Image()->name : "none");
			add_row("Sampled images", std::to_string(selected_node->Get_Sampled_Images().size()));
			add_row("Sampled image names", image_map_names(selected_node->Get_Sampled_Images()));
			add_row("Storage images", std::to_string(selected_node->Get_Storage_Images().size()));
			add_row("Storage image names", image_map_names(selected_node->Get_Storage_Images()));
			add_row("Buffers", std::to_string(selected_node->Get_Buffers().size()));
			add_row("Buffer names", buffer_names(selected_node->Get_Buffers()));
			add_row("Descriptor cache", shader_node ? (shader_node->desc_cache ? "present" : "null") : "n/a");
			add_row("Auto descriptor cache", shader_node ? (shader_node->configs.automatic_cache ? "true" : "false") : "n/a");
			add_row("Manual add", shader_node ? (shader_node->configs.manual_add ? "true" : "false") : "n/a");

			std::string shader_stages;
			if (shader_node)
			{
				for (const auto &shader : shader_node->shaders)
				{
					if (shader.second)
					{
						if (!shader_stages.empty())
						{
							shader_stages += ", ";
						}
						shader_stages += shader.first;
					}
				}
			}
			add_row("Shaders", shader_stages.empty() ? "none" : shader_stages);

			std::string dependencies;
			for (const auto &dependency : selected_node->dependencies)
			{
				if (!dependencies.empty())
				{
					dependencies += ", ";
				}
				dependencies += dependency;
				if (!node_by_name.contains(dependency))
				{
					dependencies += " (missing)";
				}
			}
			add_row("Depends on", dependencies.empty() ? "none" : dependencies);

			std::string dependents;
			for (auto *node : graph_nodes)
			{
				if (node && node->dependencies.contains(selected_node->pass_name))
				{
					if (!dependents.empty())
					{
						dependents += ", ";
					}
					dependents += node->pass_name;
				}
			}
			add_row("Used by", dependents.empty() ? "none" : dependents);

			ImGui::EndTable();
		}
	}
}
}        // namespace rendering

#endif        // IMGUI_RENDERER_HPP
