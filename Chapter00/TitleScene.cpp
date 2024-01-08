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
	Scene::LoadData();

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	//タイトルロゴ
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(img->GetWidth() * 0.5f, img->GetHeight() * 0.5f);

		a->SetPosition(Vector3(0.f, -500.f, 0.f));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(15.f)));

		auto c2dc = a->CreateComponent<Collider2DComponent>();
		/*c2dc->SetIsTrigger(true);*/
		c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.5f, img->GetHeight() * 0.5f);

	}

#if 1
	//スプライトのテスト
	for (int i = 0; i < 100; i++)
	{
		auto a = mGame->SpawnActor<Actor>();
		std::string str = std::to_string(i);
		a->SetName("Sprite" + str);
		auto mc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);
		mc->SetRect(img->GetWidth() *0.25f, img->GetHeight() * 0.25f, Vector2(-0.5f, 0.f), Vector2(1.f, 1.f));

		a->SetPosition(Vector3(0.f, 500.f + img->GetHeight() * i * 0.25f, 0.f));

		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.25f, img->GetHeight() * 0.25f);

		auto rb2dc = a->CreateComponent<RigidBody2DComponent>();
	}
#endif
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
		//mGame->SetScene(std::make_unique<TitleScene>(mGame));
	}
}