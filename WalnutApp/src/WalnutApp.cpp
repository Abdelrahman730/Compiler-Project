// ============================================================================
// Parse Tree Visualizer - Compiler Design Project
// ============================================================================
// This application visualizes parse trees generated from code tokenization
// and parsing. It uses Dear ImGui for the UI and provides an interactive
// canvas where users can view and manipulate the parse tree structure.
// ============================================================================

#include<set>
#include<cstring>
#include <queue>

#include "source.h"

#include "Walnut/Application.h"
#include "Walnut/EntryPoint.h"

#include "Walnut/Image.h"

// ============================================================================
// Constants and Global Variables
// ============================================================================

const static float CIRCLE_RADIUS = 32.0 * 2;  // Radius for parse tree nodes
Node* head = NULL;                             // Root of the parse tree
static int num_circles = 0;                    // Counter for total nodes

// ============================================================================
// Circles Class - Represents a node in the parse tree visualization
// ============================================================================
class Circles
{
public:
    int m_parent_ID;                          // ID of parent node
    int m_ID;                                 // Unique ID for this node
    ImVec2 m_pos;                            // Position on canvas
    std::string m_token_name;                // Token/symbol name to display
    std::vector<int> m_children_circles;     // IDs of child nodes
    
public:
    Circles(ImVec2 pos, std::string token_name, int parent_ID, int ID)
    {
        this->m_pos = pos;
        this->m_token_name = token_name;
        this->m_ID = ID;
        this->m_parent_ID = parent_ID;
    }

    // Check if mouse cursor is within this circle's bounds
    bool isCollisionOccured(ImVec2 cursor)
    {
        return ((cursor.x - m_pos.x) * (cursor.x - m_pos.x) +
            (cursor.y - m_pos.y) * (cursor.y - m_pos.y) <= CIRCLE_RADIUS * CIRCLE_RADIUS);
    }
};

std::vector<Circles*> circlesVec;  // Storage for all visualization nodes

// ============================================================================
// drawCircle - Recursively builds the visual representation of the parse tree
// ============================================================================
// This function traverses the parse tree and creates Circle objects for
// visualization, positioning them in a hierarchical layout.
// 
// Parameters:
//   node     - Current node in the parse tree
//   row      - Vertical level in the tree (depth)
//   col      - Horizontal position at this level
//   parentID - ID of the parent circle (for linking)
//   ID       - Current node ID
// ============================================================================
void drawCircle(Node* node, int row , int col , int parentID , int ID)
{
    std::vector<std::pair<Node*,int>> next;

    // Create root node if this is the first call
    if (parentID == -1)
    {
        circlesVec.push_back(new Circles(ImVec2((col * 200), (200 * row)), node->token_name, parentID, ID));
        parentID = num_circles;
        num_circles++;
    }
    
    // Create circles for all children of current node
    int column = 0;
    for (int i = 0 ; i < node->childrenNodes.size() ; i++ )
    {   
        circlesVec.push_back(new Circles(ImVec2((column * 200), (200 * (row + 1))), node->childrenNodes[i]->token_name, parentID, ID));
        circlesVec[parentID]->m_children_circles.push_back(num_circles);

        // Queue nodes that have children for recursive processing
        if (node->childrenNodes[i]->childrenNodes.size() > 0)
            next.push_back(std::make_pair( node->childrenNodes[i],num_circles));
        
        column++;
        num_circles++;
    }

    // Recursively process all child nodes
    for (int i = 0; i < next.size(); i++)
    {
        drawCircle(next[i].first, row + 2, 0, next[i].second, 0);
    }
}

static int rows = 0;

// ============================================================================
// ExampleLayer - Main UI Layer
// ============================================================================
class ExampleLayer : public Walnut::Layer
{
public:
	virtual void OnUIRender() override
	{
        bool openWindow = true;
		ImGui::Begin("Parse Tree Visualizer" , &openWindow, ImGuiWindowFlags_NoTitleBar);

        // UI Options
        static bool opt_enable_grid = true;
        static bool opt_enable_context_menu = false;
        
        // Modern color scheme - Cyan/Purple gradient theme
        static ImVec4 colf1 = ImVec4(0.4f, 0.8f, 1.0f, 1.0f);  // Bright cyan for nodes
        static ImVec4 colf2 = ImVec4(0.9f, 0.9f, 1.0f, 1.0f);  // Light text color

        // ====================================================================
        // Submit Button - Parse code and generate tree
        // ====================================================================
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.9f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 1.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.5f, 0.8f, 1.0f));
        
        if (ImGui::Button("Parse & Visualize", ImVec2(150, 30)))
        {
            // Reset visualization state
            rows = 0;
            num_circles = 0;
            circlesVec.clear();

            // Build regex pattern for tokenization
            std::string token_regex = "";
            for (auto op : operators) {
                token_regex += "\\" + op + "|";
            }
            for (auto symbol : parentheses) {
                token_regex += "\\" + symbol + "|";
            }
            for (auto keyword : keywords) {
                token_regex += keyword + "|";
            }
            for (auto datatype : datatypes) {
                token_regex += datatype + "|";
            }
            token_regex += identifier + "|" + number + "|" + semicolon + "|" + comment;

            // Read code from file
            std::ifstream file("code.txt");
            if (!file) {
                std::cerr << "Error opening file." << std::endl;
                return;
            }

            std::string code((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            file.close();

            // Tokenize and parse
            std::vector<Token> tokens = tokenize(code, token_regex);
            Parser parser(tokens);
            try {
                parser.parse();
                head = parser.getTree().getHead();
                drawCircle(head, rows, 1, -1 , 0);
            }
            catch (const std::runtime_error& e) {
                std::cerr << e.what() << std::endl;
            }
        }
        ImGui::PopStyleColor(3);

        // ====================================================================
        // Left Panel - Controls and Settings
        // ====================================================================
        {
            ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;
            ImGui::BeginChild("ChildL", ImVec2(ImGui::GetContentRegionAvail().x * 0.25f, ImGui::GetContentRegionAvail().y), false, window_flags);
            
            ImGui::Separator();
            ImGui::Text("Customization");
            ImGui::Separator();
            
            ImGui::ColorEdit4("Node Color", &colf1.x);
            ImGui::ColorEdit4("Text Color", &colf2.x);

            ImGui::Separator();
            ImGui::Text("View Options");
            ImGui::Separator();
            
            ImGui::Checkbox("Show Grid", &opt_enable_grid);
            
            ImGui::Separator();
            ImGui::TextWrapped("Controls:");
            ImGui::BulletText("Left Click: Drag nodes");
            ImGui::BulletText("Right Click: Pan canvas");
            ImGui::BulletText("Scroll: Zoom (future)");

            ImGui::EndChild();
        }

        ImGui::SameLine();

        // ====================================================================
        // Right Panel - Canvas for Parse Tree Visualization
        // ====================================================================
        {
            ImGuiWindowFlags window_flags = ImGuiWindowFlags_None;

            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
            ImGui::BeginChild("ChildR", ImVec2(0, ImGui::GetContentRegionAvail().y), true, window_flags);

            static ImVec2 scrolling(0.0f, 0.0f);
            static int editing_Circle = -1;
            
            // Get canvas dimensions
            ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
            ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
            if (canvas_sz.x < 50.0f) canvas_sz.x = 50.0f;
            if (canvas_sz.y < 50.0f) canvas_sz.y = 50.0f;
            ImVec2 canvas_p1 = ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);

            // Draw canvas background with modern dark theme
            ImGuiIO& io = ImGui::GetIO();
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            draw_list->AddRectFilled(canvas_p0, canvas_p1, IM_COL32(25, 28, 35, 255));  // Dark blue-gray
            draw_list->AddRect(canvas_p0, canvas_p1, IM_COL32(60, 70, 90, 255), 8.0f, 0, 2.0f);  // Subtle border

            // Invisible button for interaction
            ImGui::InvisibleButton("canvas", canvas_sz, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
            const bool is_hovered = ImGui::IsItemHovered();
            const bool is_active = ImGui::IsItemActive();
            const ImVec2 origin(canvas_p0.x + scrolling.x, canvas_p0.y + scrolling.y);
            const ImVec2 mouse_pos_in_canvas(io.MousePos.x - origin.x, io.MousePos.y - origin.y);

            // Handle node dragging
            if (is_hovered && editing_Circle == -1 && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
            {
                for (int i = 0; i < circlesVec.size(); i++)
                {
                    if (circlesVec[i]->isCollisionOccured(mouse_pos_in_canvas))
                    {
                        editing_Circle = i;
                    }
                }
            }
            if (editing_Circle != -1)
            {
                circlesVec[editing_Circle]->m_pos = mouse_pos_in_canvas;
                if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
                    editing_Circle = -1;
            }

            // Handle canvas panning
            const float mouse_threshold_for_pan = opt_enable_context_menu ? -1.0f : 0.0f;
            if (is_active && ImGui::IsMouseDragging(ImGuiMouseButton_Right, mouse_threshold_for_pan))
            {
                scrolling.x += io.MouseDelta.x;
                scrolling.y += io.MouseDelta.y;
            }

            // Context menu
            ImVec2 drag_delta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Right);
            if (opt_enable_context_menu && drag_delta.x == 0.0f && drag_delta.y == 0.0f)
                ImGui::OpenPopupOnItemClick("context", ImGuiPopupFlags_MouseButtonRight);

            // ================================================================
            // Render Grid
            // ================================================================
            draw_list->PushClipRect(canvas_p0, canvas_p1, true);
            if (opt_enable_grid)
            {
                const float GRID_STEP = 64.0f;
                for (float x = fmodf(scrolling.x, GRID_STEP); x < canvas_sz.x; x += GRID_STEP)
                    draw_list->AddLine(ImVec2(canvas_p0.x + x, canvas_p0.y), ImVec2(canvas_p0.x + x, canvas_p1.y), IM_COL32(50, 55, 65, 80));
                for (float y = fmodf(scrolling.y, GRID_STEP); y < canvas_sz.y; y += GRID_STEP)
                    draw_list->AddLine(ImVec2(canvas_p0.x, canvas_p0.y + y), ImVec2(canvas_p1.x, canvas_p0.y + y), IM_COL32(50, 55, 65, 80));
            }

            // ================================================================
            // Render Parse Tree
            // ================================================================
            if (head != NULL)
            {
                // First pass: Draw all connection lines
                for (int i = 0; i < circlesVec.size(); i++)
                {
                    for (int j = 0; j < circlesVec[i]->m_children_circles.size(); j++)
                    {
                        ImVec2 startPoint = ImVec2(origin.x + circlesVec[i]->m_pos.x, origin.y + circlesVec[i]->m_pos.y + CIRCLE_RADIUS);
                        ImVec2 endPoint = ImVec2(origin.x + circlesVec[circlesVec[i]->m_children_circles[j]]->m_pos.x, 
                                                 origin.y + circlesVec[circlesVec[i]->m_children_circles[j]]->m_pos.y - CIRCLE_RADIUS);

                        // Draw thicker, more visible connection lines
                        draw_list->AddLine(startPoint, endPoint, IM_COL32(100, 150, 200, 180), 3.0f);
                    }
                }
                
                // Second pass: Draw all nodes on top of lines
                for (int i = 0; i < circlesVec.size(); i++)
                {
                    ImVec2 center = ImVec2(origin.x + circlesVec[i]->m_pos.x, origin.y + circlesVec[i]->m_pos.y);
                    
                    // Draw filled circle with gradient effect
                    draw_list->AddCircleFilled(center, CIRCLE_RADIUS, ImColor(colf1), 32);
                    
                    // Draw outline for better definition
                    draw_list->AddCircle(center, CIRCLE_RADIUS, IM_COL32(80, 160, 220, 255), 32, 3.0f);
                    
                    // Draw inner glow effect
                    draw_list->AddCircle(center, CIRCLE_RADIUS - 5, IM_COL32(150, 200, 255, 100), 32, 2.0f);

                    // Draw token text centered
                    std::string s(circlesVec[i]->m_token_name);
                    const char* char_array = s.c_str();
                    ImVec2 text_size = ImGui::CalcTextSize(char_array);
                    draw_list->AddText(ImVec2(center.x - text_size.x * 0.5f, center.y - text_size.y * 0.5f), 
                                      ImColor(colf2), char_array);
                }
            }

            draw_list->PopClipRect();

            ImGui::EndChild();
            ImGui::PopStyleVar();
        }

		ImGui::End();
	}
};

Walnut::Application* Walnut::CreateApplication(int argc, char** argv)
{
	Walnut::ApplicationSpecification spec;
	spec.Name = "Theory of computing";

	Walnut::Application* app = new Walnut::Application(spec);
	app->PushLayer<ExampleLayer>();

	/*app->SetMenubarCallback([app]()
	{
		if (ImGui::BeginMenu("File"))
		{
			if (ImGui::MenuItem("Exit"))
			{
				app->Close();
			}
			ImGui::EndMenu();
		}
	});*/
	return app;
}


