// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

// Request GLSL 3.3
#version 330
// Inputs from vertex shader
// Tex coord
in vec2 fragTexCoord;
// Normal (in world space)
in vec3 fragNormal;
// Position (in world space)
in vec3 fragWorldPos;
// Depth Shadow
in vec4 fragShadowCoord;
in vec4 fragShadowCoord2;

// This corresponds to the outputs to the G-buffer
layout(location = 0) out vec3 outDiffuse;
layout(location = 1) out vec3 outNormal;
layout(location = 2) out vec3 outWorldPos;

// This is used for the texture sampling
uniform sampler2D uTexture;
uniform sampler2D uShadowMap;
uniform sampler2D uShadowMap2;

vec2 poissonDisk[4] = vec2[](
	vec2( -0.94201624, -0.39906216 ),
	vec2( 0.94558609, -0.76890725 ),
	vec2( -0.094184101, -0.92938870 ),
	vec2( 0.34495938, 0.29387760 )
);

void main()
{
    //Shadow map
	float bias= 0.001;
	float visibility = 1.0;

	if( texture( uShadowMap, fragShadowCoord.xy).x < 1) 
	{
		for (int i=0;i<4;i++) {
			if( texture( uShadowMap, fragShadowCoord.xy + poissonDisk[i]/900.0).x  <  fragShadowCoord.z-bias)
			{
				visibility -= 0.125;
			}
		}
	}
	else if( texture( uShadowMap2, fragShadowCoord2.xy).x < 1)
	{
		for (int i=0;i<4;i++) {
			if( texture( uShadowMap2, fragShadowCoord2.xy + poissonDisk[i]/2800.0).x  <  fragShadowCoord2.z-bias)
			{
				visibility -= 0.125;
			}
		}
	}

    // Diffuse color is sampled from texture
	outDiffuse = texture(uTexture, fragTexCoord).xyz * visibility;

    // Normal/world pos are passed directly along
	outNormal = fragNormal;
	outWorldPos = fragWorldPos;
}
