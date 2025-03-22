#include "GameEngineJEC.h"
#include "SpriteTestScene.h"
#include "Box2DTestScene.h"
#include "GameScene.h"
#include "TestComponent.h"
#include "MouseCursorActor.h"
#include "TestMouseComponent.h"

//コンストラクター
SpriteTestScene::SpriteTestScene(Game* game) : Scene(game)
{
}

//デストラクター
SpriteTestScene::~SpriteTestScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void SpriteTestScene::LoadData()
{
	Scene::LoadData();

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

#if 0
	//TestSprite
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		//sc->SetRect(64.f, 64.f);
		sc->SetRect(64.f, 64.f, Vector2(1024 / 2.f, 768 / 2.f), Vector2(1024 / 2.f, 768 / 2.f));

		float witdh = mGame->GetRenderer()->GetScreenWidth();
		float height = mGame->GetRenderer()->GetScreenHeight();

		//CenterTop
		//a->SetPosition(Vector3(0.f, 0.f + height / 2.f, 0.f));
		//Center
		a->SetPosition(Vector3(0.f, 0.f, 0.f));
		//CenterBottom
		//a->SetPosition(Vector3(0.f, 0.f - height / 2.f, 0.f));

		//LeftTop
		//a->SetPosition(Vector3(0.f - witdh/2.f, 0.f + height/2.f, 0.f));
		//Left
		//a->SetPosition(Vector3(0.f - witdh/2.f, 0.f, 0.f));
		//LeftBottom
		//a->SetPosition(Vector3(0.f - witdh/2.f, 0.f - height/2.f, 0.f));

		//RightTop
		//a->SetPosition(Vector3(0.f + witdh/2.f, 0.f + height/2.f, 0.f));
		//Right
		//a->SetPosition(Vector3(0.f + witdh/2.f, 0.f, 0.f));
		//RightBottom
		//a->SetPosition(Vector3(0.f + witdh/2.f, 0.f - height/2.f, 0.f));

		//a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(15.f)));
	}

	//TestSprite
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(256, 256, Vector2(0, 0), Vector2(1024 / 2, 768));
		a->SetPosition(Vector3(100.f, 100.f, 0.f));
	}
#endif
	//Static block
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Block00");
		a->SetPosition(Vector3(-50.f, 50.f, 0.f));
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(img->GetWidth() * 0.2f, img->GetHeight() * 0.2f);
		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.2f, img->GetHeight() * 0.2f);

		auto tc = a->CreateComponent<TestComponent>();
	}
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Block01");
		a->SetPosition(Vector3(50.f, 50.f, 0.f));
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(img->GetWidth() * 0.2f, img->GetHeight() * 0.2f);
		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.2f, img->GetHeight() * 0.2f);

		auto tc = a->CreateComponent<TestComponent>();
	}
	//Rigid
#if 0
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Mouse");
		a->SetPosition(Vector3(0.f, 300.f, 0.f));
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		//sc->SetRect(img->GetWidth() * 0.1f, img->GetHeight() * 0.1f);
		sc->SetRect(1, 1);
		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->SetIsTrigger(true);
		//c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.1f, img->GetHeight() * 0.1f);
		c2dc->InitCollisionObject(Vector3::Zero, 1, 1);

		auto rb2dc = a->CreateComponent<RigidBody2DComponent>();
		//rb2dc->SetGravity(Vector2::Zero);

		auto tc = a->CreateComponent<TestComponent>();
	}
#else
	{
		auto a = mGame->SpawnActor<MouseCursorActor>();
		auto tmc = a->CreateComponent<TestMouseComponent>();
		auto tc = a->CreateComponent<TestComponent>();
	}
#endif
}

//データのアンロード（シーン切り替え時の終わりに実行）
void SpriteTestScene::UnloadData()
{
	Scene::UnloadData();
}

//更新処理
void SpriteTestScene::UpdateGame()
{
	Scene::UpdateGame();
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void SpriteTestScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void SpriteTestScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<Box2DTestScene>(mGame));
	}
}
