#version 330 core

in vec2 uv;

out vec4 FragColor;


void main()
{
   if(uv.y > 0){
      FragColor = vec4(vec3(.0f, .8f, 1.0f)*(uv.y*.5f+.5f), 1.0f);
      vec3 horizonColor = vec3(0.10, 0.13, 0.25);
      vec3 topColor = vec3(0.01, 0.02, 0.07);
      FragColor = vec4(horizonColor * (1 - uv.y) + topColor * uv.y, 1.0);

   }
   else{
      FragColor = vec4(.2f, .2f, .2f, 1.0f);
   }
}
