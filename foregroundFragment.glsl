#version 330 core

in vec2 uv;

out vec4 FragColor;

uniform sampler2D texture0;

void main()
{
   bool horizontal = abs(uv.x) < 0.025 && abs(uv.y) < 0.003;
   bool vertical = abs(uv.x) < 0.002 && abs(uv.y) < 0.033;
   if (horizontal || vertical){
      FragColor = vec4(1.0, 1.0, 1.0, 1.0);
      return;
   }

   if(uv.y > -.75){
        if(uv.y < -.5 && (uv.x > -.125f && uv.x < .125)){
             FragColor = texture(texture0, (uv*-1.f ));
             vec2 handUV = vec2((uv.x + 0.125) / 0.25, 1 - (uv.y + 0.75) / 0.25);
             FragColor = texture(texture0, handUV);
        }
        else discard;
   }
   else{
      FragColor = vec4(.8f, .0f, .0f, 1.0f);
      FragColor = vec4(0.0, 0.8, 1.0, 0.35);
   }
}
