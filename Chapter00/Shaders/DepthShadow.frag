// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

// Request GLSL 3.3
#version 330

// This corresponds to the output color to the color buffer
layout(location = 0) out float outColor;

void main()
{	
	// OpenGLがやってくれるので、本当は必要ない
	//outColor = gl_FragCoord.x;
}
