#include <raylib.h>
#include <string>
#include <vector>
#include <iostream>

enum Click_States{
    no_click = 0,
    left_click = 1,
    right_click = 2,
    left_click_hold = 3,
    right_click_hold = 4,
    key_click = 5
};

struct Button{
    Vector2 pos;
    const int width;
    const int height;
    Color colour;

    Vector2 mouse_offset;
    bool is_dragged = false;
 
    void drag_behaviour(const Vector2& mouse_pos){
        if(!is_dragged){
            is_dragged = true;

            mouse_offset.x = mouse_pos.x - pos.x;
            mouse_offset.y = mouse_pos.y - pos.y;
            return;
        }

        if(is_dragged){
            pos.x = mouse_pos.x - mouse_offset.x;
            pos.y = mouse_pos.y - mouse_offset.y;
            return;
        }
    }

    void update(const Vector2& mouse_pos, const Click_States& click_type){
        if(click_type == left_click_hold){
            colour = GREEN;
            return;
        }

        if(click_type == right_click_hold){
            drag_behaviour(mouse_pos);
            return;
        }
        
        if(IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)){
            is_dragged = false;
            return;
        }
    }

    void draw(){
        DrawRectangle(static_cast<int>(pos.x), static_cast<int>(pos.y), width, height, colour);
        colour = RED;
    }
};

struct Textbox{
    Vector2 box_pos;
    const int box_width;
    const int box_height;

    Color box_colour;
    Color text_colour;

    std::string text;
    bool is_typing = false;

    Color flicker_colour;
    float flicker_brightness = 1.0;
    int counter = 0;

    void update(const Click_States& click_type, const int& key_pressed){
        if(!is_typing){
            if(click_type == left_click){
                is_typing = true;
                box_colour = Fade(RAYWHITE, 0.5f);
            }
            return;
        }
        
        if(is_typing){
            if(counter <= 1500){
                counter++;
            }
            
            if(counter >= 1500){
                counter = 0;
                flicker_brightness = 1 - flicker_brightness;
            }

            flicker_colour = ColorAlpha(WHITE, flicker_brightness);

            if(click_type == left_click){
                is_typing = false;
                box_colour = RAYWHITE;
                flicker_colour = ColorAlpha(WHITE, 0);
                return;
            }
            
            if(key_pressed != 0){
                text.push_back(static_cast<char>(key_pressed));
                return;
            }

            if(IsKeyPressed(KEY_BACKSPACE) && !text.empty()){
                text.pop_back();
                return;
            }
        }
    }

    void draw(){
        const int text_width = MeasureText(text.c_str(), box_height/2);
        const int start_of_text_x = static_cast<int>(box_pos.x) + (box_width - text_width)/2;
        const int start_of_text_y = static_cast<int>(box_pos.y) + 13;

        DrawRectangle(static_cast<int>(box_pos.x), static_cast<int>(box_pos.y), static_cast<int>(box_width), static_cast<int>(box_height), box_colour);
        DrawText(text.c_str(), start_of_text_x, start_of_text_y, box_height/2, text_colour);
        DrawLine(
            start_of_text_x + text_width + 5,
            start_of_text_y,
            start_of_text_x + text_width + 5,
            start_of_text_y + box_height/2,
            flicker_colour
        );
    }
};

struct Slider{
    Vector2 line_start;
    Vector2 line_end;

    Vector2 circle_center;
    float circle_radius;

    Color line_colour;
    Color circle_colour;

    bool is_sliding = false;

    bool is_left_clicked(const Vector2& mouse_pos){
        if(CheckCollisionPointCircle(mouse_pos, circle_center, circle_radius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            return true;
        } else{
            return false;
        }
    }

    void draw(const Vector2 mouse_pos){
        if(!is_sliding){
            if(is_left_clicked(mouse_pos)){
                is_sliding = true;
            }

        } else{
            circle_center.x += (mouse_pos.x - circle_center.x);
        }

        if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
            is_sliding = false;
        }

        if(circle_center.x < line_start.x){
            circle_center.x = line_start.x;
        } else if(circle_center.x > line_end.x){
            circle_center.x = line_end.x;
        }

        DrawLine(static_cast<int>(line_start.x), static_cast<int>(line_start.y), static_cast<int>(line_end.x), static_cast<int>(line_end.y), line_colour);
        DrawCircle(static_cast<int>(circle_center.x), static_cast<int>(circle_center.y), circle_radius, circle_colour);
    }
};

struct Element_configuration{
    Vector2 pos;
    Vector2 size;
    Color block_colour;

    std::string pos_input_x;
    std::string pos_input_y;
    std::string size_input_x;
    std::string size_input_y;

    void draw(){
        DrawRectangle(pos.x, pos.y, size.x, size.y, block_colour);
    }
};

struct GUI{
    std::vector<Button> button_list;
    std::vector<Textbox> textbox_list;
    Element_configuration control_block{Vector2{0, 570}, Vector2{150, 150}, RAYWHITE};

    void instantiate_button(Vector2 mouse_pos){
        mouse_pos.x -= 100.0/2;
        mouse_pos.y -= 50.0/2;

        button_list.emplace_back(mouse_pos, 100, 50, RED);
    }

    void instantiate_textbox(Vector2 mouse_pos){
        mouse_pos.x -= 100.0/2;
        mouse_pos.y -= 50.0/2;

        textbox_list.emplace_back(mouse_pos, 100, 50, RAYWHITE, ORANGE);
    }

    void check_for_collisions(const Vector2& mouse_pos, const Click_States& click_type, const int& key_input){
        if(click_type == key_click){
            for(int i = 0; i < textbox_list.size(); i++){
                Textbox& current_text_box = textbox_list[i];

                if(current_text_box.is_typing){
                    current_text_box.update(key_click, key_input);
                }
            }
            return;
        }

        for(int i = 0; i < button_list.size(); i++){
            Button& current_button = button_list[i];

            bool is_clicked= CheckCollisionPointRec(
                mouse_pos, 
                Rectangle{
                    current_button.pos.x,
                    current_button.pos.y,
                    static_cast<float>(current_button.width),
                    static_cast<float>(current_button.height)
                }
            );

            if(is_clicked){
                current_button.update(mouse_pos, click_type);
            }
        }

        for(int i = 0; i < textbox_list.size(); i++){
            Textbox& current_text_box = textbox_list[i];

            bool is_clicked= CheckCollisionPointRec(
                mouse_pos, 
                Rectangle{
                    current_text_box.box_pos.x,
                    current_text_box.box_pos.y,
                    static_cast<float>(current_text_box.box_width),
                    static_cast<float>(current_text_box.box_height)
                }
            );

            if(is_clicked){
                current_text_box.update(click_type, 0);
                return;
            }
        }
    }

    void update_all(const Vector2& mouse_pos){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            check_for_collisions(mouse_pos, left_click, 0);
            return;
        }
        
        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
            check_for_collisions(mouse_pos, right_click, 0);
            return;
        }

        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            check_for_collisions(mouse_pos, left_click_hold, 0);
            return;
        }
        
        if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
            check_for_collisions(mouse_pos, right_click_hold, 0);
            return;
        } 

        const int key_pressed = GetCharPressed();
        if(key_pressed != 0){
            check_for_collisions(mouse_pos, key_click, key_pressed);
            return;
        }

        for(int i = 0; i < textbox_list.size(); i++){
            Textbox& current_text_box = textbox_list[i];

            if(current_text_box.is_typing){
                current_text_box.update(no_click, 0);
            }
        }
    }

    void draw_all(){
        if(!button_list.empty()){
            for(int i = 0; i < button_list.size(); i++){
                button_list[i].draw();
            }
        }

        if(!textbox_list.empty()){ 
            for(int i = 0; i < textbox_list.size(); i++){
                textbox_list[i].draw();
            }
        }
    }
};

int main(){ 
    SetConfigFlags(FLAG_WINDOW_UNDECORATED);

    const int window_width = 1280;
    const int window_height = 720;
    InitWindow(window_width, window_height, "GUI_WIZARD");
    ShowCursor();

    GUI GUI_manager; 

    Vector2 button_pos;
    const int button_width = 100;
    const int button_height = 50;
    button_pos.x = static_cast<float>(window_width)/2 - static_cast<float>(button_width)/2;
    button_pos.y = static_cast<float>(window_height)/2 - static_cast<float>(button_height)/2;

    GUI_manager.button_list.emplace_back(button_pos, button_width, button_height, RED);
    Slider slider_entity{Vector2{button_pos.x, button_pos.y + 100}, Vector2{button_pos.x + button_width, button_pos.y +100}, Vector2{button_pos.x, button_pos.y + 100}, 8, BLUE, RAYWHITE};

    Vector2 mouse_pos;

    while(!WindowShouldClose()){
        mouse_pos = GetMousePosition();

        if(IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Q)){
            GUI_manager.instantiate_button(mouse_pos);
        }

        if(IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_W)){
            GUI_manager.instantiate_textbox(mouse_pos);
        }

        GUI_manager.update_all(mouse_pos);
        
        BeginDrawing();
            ClearBackground(BLACK);
            GUI_manager.draw_all();
            slider_entity.draw(mouse_pos);
        EndDrawing();
    }
}