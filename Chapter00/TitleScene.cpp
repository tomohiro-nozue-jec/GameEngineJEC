#include "GameEngineJEC.h"

#include "TitleScene.h"
#include "GameScene.h"
#include "SampleGame00Scene.h"
#include "SampleComponent.h"

TitleScene::TitleScene(Game* game) : Scene(game)
{
}

void TitleScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	//ƒXƒvƒ‰ƒCƒg
	{
		auto a = mGame->SpawnActor<Actor>();
		auto mc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);

		a->SetScale(0.5);
		a->SetPosition(Vector3(0.f, -500.f, 0.f));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(15.f)));

		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, Vector2(img->GetWidth() * 0.5f * 0.5f, img->GetHeight() * 0.5f * 0.5f));

		auto sc = a->CreateComponent<SampleComponent>();
	}

	//ƒXƒvƒ‰ƒCƒg
	for (int i = 0; i < 3; i++)
	{
		auto a = mGame->SpawnActor<Actor>();
		auto mc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);

		a->SetScale(0.25);
		a->SetPosition(Vector3(0.f, 500.f + img->GetHeight() * i * 0.25f, 0.f));

		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, Vector2(img->GetWidth() * 0.5f * 0.25f, img->GetHeight() * 0.5f * 0.25f));

		auto rb2dc = a->CreateComponent<RigidBody2DComponent>();
	}
}

void TitleScene::UnloadData()
{
	Scene::UnloadData();
}

void TitleScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}