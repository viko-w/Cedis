#include "render/render.h"


int main(){
    cedis::Render *render = new cedis::Render();

    render->initWindow("shaders/default.vert", "shaders/default.frag");

    return 0;
}