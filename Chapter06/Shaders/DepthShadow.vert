// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

// Request GLSL 3.3
#version 330

// Uniforms for world transform and view-proj
uniform mat4 uDepthVP;
uniform mat4 uWorldTransform;

// Attribute 0 is position
layout(location = 0) in vec3 inPosition;

void main()
{
	gl_Position =  vec4(inPosition,1) * uWorldTransform * uDepthVP ;
}
