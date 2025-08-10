#include "GameEngineJEC.h"
#include "Box2DTestScene.h"
#include "SpriteTestScene.h"


//コンストラクター
Box2DTestScene::Box2DTestScene(Game* game) : Scene(game)
{
}

//デストラクター
Box2DTestScene::~Box2DTestScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void Box2DTestScene::LoadData()
{
	Scene::LoadData();

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	//スプライトのbox2d確認用のテスト
	for (int i = 0; i < 100; i++)
	{
		auto a = mGame->SpawnActor<Actor>();
		std::string str = std::to_string(i);
		a->SetName("Sprite" + str);
		auto mc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);
		mc->SetRect(img->GetWidth() * 0.25f, img->GetHeight() * 0.25f, Vector2(-0.5f, 0.f), Vector2(1.f, 1.f));

		a->SetPosition(Vector3(0.f, 500.f + img->GetHeight() * i * 0.25f, 0.f));

		auto c2dc = a->CreateComponent<Collider2DComponent>();
		c2dc->InitCollisionObject(Vector3::Zero, img->GetWidth() * 0.25f, img->GetHeight() * 0.25f);

		auto rb2dc = a->CreateComponent<RigidBody2DComponent>();
	}

	//土台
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
}

//データのアンロード（シーン切り替え時の終わりに実行）
void Box2DTestScene::UnloadData()
{
	Scene::UnloadData();
}

//更新処理
void Box2DTestScene::UpdateGame()
{
	Scene::UpdateGame();
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void Box2DTestScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void Box2DTestScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<SpriteTestScene>(mGame));
	}
}
