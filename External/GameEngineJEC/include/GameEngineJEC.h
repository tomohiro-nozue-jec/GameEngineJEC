#pragma once
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <fstream>
#include <sstream>
#include <rapidjson/document.h>
#include <string>

#include "Shader.h"
#include "Game.h"
#include "GameMain.h"
#include "Scene.h"
#include "JecMath.h"

//Actor
#include "Actor.h"
#include "PlaneActor.h"
#include "ArrowActor.h"
#include "CapsuleActor.h"
#include "CubeActor.h"
#include "CylinderActor.h"
#include "SphereActor.h"
#include "TargetActor.h"
#include "FollowActor.h"
#include "ControllerActor.h"
#include "AIControllerActor.h"
#include "PlayerControllerActor.h"
#include "PawnActor.h"
#include "MouseCursorActor.h"

//Component
#include "Component.h"
#include "SceneComponent.h"
#include "FollowCamera.h"
#include "AudioComponent.h"
#include "BoxColliderComponent.h"
#include "CameraComponent.h"
#include "CapsuleColliderComponent.h"
#include "ColliderComponent.h"
#include "Collider2DComponent.h"
#include "CylinderColliderComponent.h"
#include "DialogBox.h"
#include "EffectComponent.h"
#include "MeshComponent.h"
#include "MoveComponent.h"
#include "PlaneColliderComponent.h"
#include "PointLightComponent.h"
#include "RigidBodyComponent.h"
#include "RigidBody2DComponent.h"
#include "SelfKillTimerComponent.h"
#include "SkeletalMeshComponent.h"
#include "SphereColliderComponent.h"
#include "SpriteComponent.h"
#include "StaticPlaneColliderComponent.h"
#include "TargetComponent.h"
#include "AnimationControllerComponent.h"
#include "AIControllerComponent.h"
#include "ArrowComponent.h"
#include "CharacterMoveComponent.h"
#include "InputComponent.h"
#include "TimeLineComponent.h"
#include "AbilitySystemComponent.h"
#include "SpringArmComponent.h"

//Entity
#include "Entity.h"
#include "EntityRegistry.h"
#include "ExecutionMode.h"

//ComponentData
#include "TransformData.h"
#include "VelocityData.h"
#include "LifetimeData.h"
#include "ComponentDataPool.h"

//System(ECS)
#include "MovementSystem.h"

//System
#include "Renderer.h"
#include "EffectSystem.h"
#include "InputSystem.h"
#include "AudioSystem.h"
#include "GBuffer.h"
#include "MirrorCamera.h"

// Mesh & Animation
#include "Mesh.h"
#include "VertexArray.h"
#include "Texture.h"
#include "MatrixPalette.h"
#include "Skeleton.h"
#include "Animation.h"
#include "BoneTransform.h"
#include "PauseMenu.h"
#include "StateMachine.h"

// UI
#include "UIScreen.h"
#include "HUD.h"

// GameAbilitySystem
#include "TagManager.h"
#include "TagContainer.h"
#include "GameplayAbility.h"
#include "GameplayAbilitySpec.h"
#include "GameplayEffect.h"
#include "GameplayEventData.h"

#include "PhysWorldEx.h"
#pragma warning(disable : 4099)
#include "PhysBox2D.h"
#pragma warning(default : 4099)

// SoundEvent
#include "SoundEvent.h"

// Font & PrintString
#include "Font.h"
#include "PrintString.h"

// BulletPhysics
#pragma warning(disable : 4099)
#include "btBulletDynamicsCommon.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"
#pragma warning(default : 4099)

//RxCPP
#include "rx.hpp"
namespace Rx {
	using namespace rxcpp;
	using namespace rxcpp::sources;
	using namespace rxcpp::operators;
	using namespace rxcpp::util;
}

//RecastNavigation
#include "Recast.h"
#include "DetourNavMesh.h"
#include "DetourNavMeshBuilder.h"

