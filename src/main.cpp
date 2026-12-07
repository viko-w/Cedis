#include <render/render.hpp>


int main(){
    cedis::Render *render = new cedis::Render();

    render->initWindow("shaders/default.vert", "shaders/default.frag");
    delete render;

    return 0;
}