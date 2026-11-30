#include "editor_ui.hpp"
#include <cstring>
#include <algorithm>
#include <vector>
namespace dce {
static const char* vs=R"(#version 300 es
layout(location=0) in vec2 aPos;
uniform vec2 uResolution;
void main(){vec2 p=vec2(aPos.x/uResolution.x*2.0-1.0,1.0-aPos.y/uResolution.y*2.0);gl_Position=vec4(p,0,1);})";
static const char* fs=R"(#version 300 es
precision mediump float;uniform vec3 uColor;out vec4 outColor;void main(){outColor=vec4(uColor,1.0);})";
static GLuint compile(GLenum type,const char* src){GLuint s=glCreateShader(type);glShaderSource(s,1,&src,nullptr);glCompileShader(s);GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){glDeleteShader(s);return 0;}return s;}
static const char* glyph(char c){
 switch(c){
 case 'A':return "011101000110001111111000110001";case 'B':return "111101000110001111101000110001";case 'C':return "011111000010000100001000010000";case 'D':return "111101000110001100011000110001";
 case 'E':return "111111000010000111111000010000";case 'F':return "111111000010000111101000010000";case 'G':return "011111000010000101111000110001";case 'H':return "100011000110001111111000110001";
 case 'I':return "111110010000100001000010011111";case 'J':return "001110001000010000101001010110";case 'K':return "100011001010100110001010010001";case 'L':return "100001000010000100001000011111";
 case 'M':return "100011101110101100011000110001";case 'N':return "100011100110101100111000110001";case 'O':return "011101000110001100011000101110";case 'P':return "111101000110001111101000010000";
 case 'Q':return "011101000110001100011010101110";case 'R':return "111101000110001111101010010001";case 'S':return "011111000010000011110000111110";case 'T':return "111110010000100001000010000100";
 case 'U':return "100011000110001100011000101110";case 'V':return "100011000110001100011010001100";case 'W':return "100011000110001101011101110001";case 'X':return "100011010001100010001010010001";
 case 'Y':return "100011000101010001000010000100";case 'Z':return "111110000100010001000100011111";
 case '0':return "011101000110011101011100110001";case '1':return "001000110000100001000010000100";case '2':return "011101000100001001100100011111";case '3':return "111110000100001011110000111110";
 case '4':return "000100011001010100101111100010";case '5':return "111111000010000111110000111110";case '6':return "011111000010000111111000110001";case '7':return "111110000100010001000010000100";
 case '8':return "011101000110001011101000110001";case '9':return "011101000110001011110000111110";
 case ':':return "000000010000100000000010000100";case '.':return "000000000000000000000000001000";case '-':return "000000000000000111110000000000";case '_':return "000000000000000000000000011111";case '/':return "000010001000100010001000010000";
 default:return nullptr;
 }
}
void EditorUI::initialize(){
 GLuint a=compile(GL_VERTEX_SHADER,vs),b=compile(GL_FRAGMENT_SHADER,fs);if(!a||!b)return;
 program_=glCreateProgram();glAttachShader(program_,a);glAttachShader(program_,b);glLinkProgram(program_);glDeleteShader(a);glDeleteShader(b);
 GLint ok=0;glGetProgramiv(program_,GL_LINK_STATUS,&ok);if(!ok){glDeleteProgram(program_);program_=0;return;}
 resolution_=glGetUniformLocation(program_,"uResolution");color_=glGetUniformLocation(program_,"uColor");
 glGenBuffers(1,&vbo_);ready_=true;
}
void EditorUI::rect(float x,float y,float w,float h,float r,float g,float b){
 if(!ready_)return;const float v[]={x,y,x+w,y,x+w,y+h,x,y,x+w,y+h,x,y+h};
 glUseProgram(program_);glUniform2f(resolution_,float(w_),float(h_));glUniform3f(color_,r,g,b);
 glBindBuffer(GL_ARRAY_BUFFER,vbo_);glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_STREAM_DRAW);glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,nullptr);glDrawArrays(GL_TRIANGLES,0,6);
}
void EditorUI::text(float x,float y,const std::string&s,float k,float r,float g,float b){
 if(!ready_)return;std::vector<float> v;v.reserve(s.size()*150);
 for(char c:s){if(c==' '){x+=4*k;continue;}const char*bits=glyph(c);if(bits){for(int yy=0;yy<6;yy++)for(int xx=0;xx<5;xx++){if(bits[yy*5+xx]=='1'){float a=x+xx*k,z=y+yy*k;v.insert(v.end(),{a,z,a+k,z,a+k,z+k,a,z,a+k,z+k,a,z+k});}}}x+=6*k;}
 if(v.empty())return;glUseProgram(program_);glUniform2f(resolution_,float(w_),float(h_));glUniform3f(color_,r,g,b);glBindBuffer(GL_ARRAY_BUFFER,vbo_);glBufferData(GL_ARRAY_BUFFER,v.size()*sizeof(float),v.data(),GL_STREAM_DRAW);glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,nullptr);glDrawArrays(GL_TRIANGLES,0,static_cast<GLsizei>(v.size()/2));
}
void EditorUI::draw(){
 if(!ready_||w_<1||h_<1)return;
 glDisable(GL_DEPTH_TEST);
 const float top=38,side=std::max(110.0f,float(w_)*0.20f),right=std::max(105.0f,float(w_)*0.21f),bottom=70;
 // transparent viewport: preserve the 3D scene behind editor panels
 rect(0,0,float(w_),top,0.105f,0.115f,0.145f);
 text(10,12,"SALAH ENGINE",2.0f,0.90f,0.92f,1.0f);
 text(float(w_)*0.32f,13,"SCENE  GAME",1.35f,0.70f,0.75f,0.80f);\n rect(float(w_)-238,4,68,30,0.20f,0.25f,0.32f);text(float(w_)-225,13,"ADD",1.6f,0.90f,0.92f,1.0f);\n rect(float(w_)-160,4,68,30,0.20f,0.25f,0.32f);text(float(w_)-147,13,"PLAY",1.6f,0.40f,0.95f,0.65f);\n rect(float(w_)-82,4,74,30,0.20f,0.25f,0.32f);text(float(w_)-70,13,"SAVE",1.6f,0.95f,0.75f,0.30f);
 rect(0,top,side,float(h_)-top-bottom,0.085f,0.095f,0.12f);
 if(sceneOpen_){text(8,top+9,"SCENE",1.6f,0.95f,0.70f,0.28f);text(12,top+27,"WORLD",1.45f,0.8f,0.85f,0.9f);text(16,top+43,"STAGE",1.45f,0.75f,0.78f,0.82f);text(16,top+58,"PLAYER",1.45f,0.35f,0.9f,0.75f);text(16,top+73,"CAMERA",1.45f,0.7f,0.8f,0.9f);}
 float vx=side,vy=top,vw=float(w_)-side-right,vh=float(h_)-top-bottom;
 // viewport intentionally transparent so 3D content remains visible
 text(vx+8,vy+8,"3D VIEWPORT",1.6f,0.45f,0.55f,0.62f);
 rect(float(w_)-right,top,right,float(h_)-top-bottom,0.085f,0.095f,0.12f);
 if(inspectorOpen_){text(float(w_)-right+8,top+9,"INSPECTOR",1.5f,0.95f,0.70f,0.28f);text(float(w_)-right+8,top+28,"TRANSFORM",1.35f,0.8f,0.85f,0.9f);text(float(w_)-right+8,top+45,"POSITION",1.35f,0.65f,0.72f,0.8f);text(float(w_)-right+8,top+62,"ROTATION",1.35f,0.65f,0.72f,0.8f);text(float(w_)-right+8,top+79,"SCALE",1.35f,0.65f,0.72f,0.8f);}
 rect(0,float(h_)-bottom,float(w_),bottom,0.10f,0.11f,0.14f);
 if(bottomOpen_){text(9,float(h_)-bottom+10,"OUTPUT  DEBUGGER  ASSETS",1.45f,0.72f,0.76f,0.83f);text(9,float(h_)-bottom+28,"READY - GLES3 - 60 FPS TARGET",1.35f,0.40f,0.85f,0.65f);}
 glEnable(GL_DEPTH_TEST);
}
bool EditorUI::tap(float x,float y){
 if(y<38){if(x<110){sceneOpen_=!sceneOpen_;return true;}if(x>float(w_)-120){inspectorOpen_=!inspectorOpen_;return true;}if(x>float(w_)-240){bottomOpen_=!bottomOpen_;return true;}if(x>float(w_)*0.28f&&x<float(w_)*0.62f){bottomOpen_=!bottomOpen_;return true;}}
 if(y>float(h_)-70){bottomOpen_=!bottomOpen_;return true;}
 return x<120||x>float(w_)-125;
}
}
