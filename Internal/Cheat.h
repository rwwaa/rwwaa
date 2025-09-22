#pragma once
#include "bees.h"
#include <corecrt_math_defines.h>
#include <vector>
#include <regex>

template <typename DataType>
inline bool write(uintptr_t address, DataType ValueToWrite)
{
	if (IsBadWritePtr(reinterpret_cast<LPVOID>(address), sizeof(DataType)))
		return false;

	*reinterpret_cast<DataType*>(address) = ValueToWrite;
	return true;
}
#define UCONST_Pi			3.1415926
#define URotationToRadians  UCONST_Pi / 180

static SDK::FVector RotationToVector(SDK::FRotator R)
{
	SDK::FVector Vec;
	float fYaw = R.Yaw * URotationToRadians;
	float fPitch = R.Pitch * URotationToRadians;
	float CosPitch = cos(fPitch);
	Vec.X = cos(fYaw) * CosPitch;
	Vec.Y = sin(fYaw) * CosPitch;
	Vec.Z = sin(fPitch);

	return Vec;
}

static float Size(SDK::FVector& v)
{
	return sqrt(v.X * v.X + v.Y * v.Y + v.Z * v.Z);
}

static void Normalize(SDK::FVector& v)
{
	float size = Size(v);

	if (!size)
		v.X = v.Y = v.Z = 1;
	else
	{
		v.X /= size;
		v.Y /= size;
		v.Z /= size;
	}
}

static void GetAxes(SDK::FRotator R, SDK::FVector& X, SDK::FVector& Y, SDK::FVector& Z)
{
	X = RotationToVector(R);
	Normalize(X);
	R.Yaw += 89.8f;
	SDK::FRotator R2 = R;
	R2.Pitch = 0.0f;
	Y = RotationToVector(R2);
	Normalize(Y);
	Y.Z = 0.0f;
	R.Yaw -= 89.8f;
	R.Pitch += 89.8f;
	Z = RotationToVector(R);
	Normalize(Z);
}

static SDK::FVector VectorSubtract(SDK::FVector va, SDK::FVector vb)
{
	SDK::FVector out;

	out.X = va.X - vb.X;
	out.Y = va.Y - vb.Y;
	out.Z = va.Z - vb.Z;

	return out;
}

static float Dot(const SDK::FVector& V1, const SDK::FVector& V2)
{
	return (V1.X * V2.X + V1.Y * V2.Y + V1.Z * V2.Z);
}

class c_cheat {
	static SDK::FVector2D BoneToScreenLocation(SDK::APlayerController* Controller, SDK::ABaseCharacter* Player, int BoneId)
	{
		if (!Controller || !Player || !Player->mesh)
			return { 0, 0 };

		SDK::USkeletalMeshComponent* Mesh = Player->mesh;

		SDK::FVector BoneLocation = Mesh->GetSocketLocation(Mesh->GetBoneName(BoneId));
		SDK::FVector2D BoneScreenLocation;

		if (Controller->ProjectWorldLocationToScreen(BoneLocation, &BoneScreenLocation, false))
			return BoneScreenLocation;

		return { 0, 0 };
	}

public:
	static inline SDK::FVector2D Screen = {
			static_cast<float>(GetSystemMetrics(SM_CXSCREEN)),
			static_cast<float>(GetSystemMetrics(SM_CYSCREEN))
	};

	static inline SDK::FVector2D ScreenCenter = {
		Screen.X / 2.f,
		Screen.Y / 2.f
	};

	static float Distance2D(SDK::FVector2D main, SDK::FVector2D other)
	{
		float dx = main.X - other.X;
		float dy = main.Y - other.Y;
		return std::sqrt(dx * dx + dy * dy);
	}

	static void DoSilentAim(SDK::AHumanCharacter* Player, SDK::AZombieCharacter* target)
	{
		auto part = SDK::EPartType::head;

		if (!Player)
			return;

		// Check if we have authority
		if (Player->HasAuthority())
		{
			std::cout << "Has Authority\n";
		}
		else {
			std::cout << "No Authority\n";
		}

		Player->Server_ForceZombieBodyCut(target, part);

		std::cout << "Cuted\n";
	}

	static void Vacuum(SDK::AZombieCharacter* Monster, SDK::ACharacter* Player) {

		SDK::FVector PlayerLocation = Player->K2_GetActorLocation();
		SDK::FRotator PlayerRotation = Player->K2_GetActorRotation();

		float YawRad = PlayerRotation.Yaw * (3.14159265358979323846f / 180.0f);
		float PitchRad = PlayerRotation.Pitch * (3.14159265358979323846f / 180.0f);

		SDK::FVector ForwardVector;
		ForwardVector.X = std::cos(YawRad) * std::cos(PitchRad);
		ForwardVector.Y = std::sin(YawRad) * std::cos(PitchRad);
		ForwardVector.Z = std::sin(PitchRad);

		float Length = std::sqrt(ForwardVector.X * ForwardVector.X +
			ForwardVector.Y * ForwardVector.Y +
			ForwardVector.Z * ForwardVector.Z);

		if (Length > 0.0f)
		{
			ForwardVector.X /= Length;
			ForwardVector.Y /= Length;
			ForwardVector.Z /= Length;
		}

		float Distance = 300.0f;
		SDK::FVector NewLocation = PlayerLocation + (ForwardVector * Distance);

		Monster->K2_SetActorLocation(NewLocation, false, nullptr, true);
	}

	static void VacuumLoot(SDK::ALootItemBox* Monster, SDK::ACharacter* Player) {

		SDK::FVector PlayerLocation = Player->K2_GetActorLocation();
		SDK::FRotator PlayerRotation = Player->K2_GetActorRotation();

		float YawRad = PlayerRotation.Yaw * (3.14159265358979323846f / 180.0f);
		float PitchRad = PlayerRotation.Pitch * (3.14159265358979323846f / 180.0f);

		SDK::FVector ForwardVector;
		ForwardVector.X = std::cos(YawRad) * std::cos(PitchRad);
		ForwardVector.Y = std::sin(YawRad) * std::cos(PitchRad);
		ForwardVector.Z = std::sin(PitchRad);

		float Length = std::sqrt(ForwardVector.X * ForwardVector.X +
			ForwardVector.Y * ForwardVector.Y +
			ForwardVector.Z * ForwardVector.Z);

		if (Length > 0.0f)
		{
			ForwardVector.X /= Length;
			ForwardVector.Y /= Length;
			ForwardVector.Z /= Length;
		}

		float Distance = 50.0f;
		SDK::FVector NewLocation = PlayerLocation + (ForwardVector * Distance);

		Monster->K2_SetActorLocation(NewLocation, false, nullptr, true);
	}

	static void Tick()
	{

		SDK::UWorld* Gworld = Gworld->GetWorld();
		if (!Gworld)
			return;

		SDK::UGameInstance* GameInstance = Gworld->OwningGameInstance;
		if (!GameInstance)
			return;

		SDK::ULocalPlayer* LocalPlayer = GameInstance->LocalPlayers[0];
		if (!LocalPlayer)
			return;

		SDK::APlayerController* PlayerController = LocalPlayer->PlayerController;
		if (!PlayerController)
			return;

		SDK::APlayerState* SelfPlayerState = PlayerController->PlayerState;
		if (!SelfPlayerState)
			return;

		SDK::APlayerController* SelfPlayerController = LocalPlayer->PlayerController;
		if (!SelfPlayerController)
			return;

		SDK::ACharacter* SelfPlayerCharacter = static_cast<SDK::ACharacter*>(PlayerController->AcknowledgedPawn);
		if (!SelfPlayerCharacter)
			return;

		SDK::UKismetMathLibrary* MathLib = NULL;
		if (!MathLib) 
			MathLib = (SDK::UKismetMathLibrary*)SDK::UKismetMathLibrary::GetDefaultObj();

		if (!MathLib) 
			MathLib = (SDK::UKismetMathLibrary*)SDK::UKismetMathLibrary::StaticClass();

		SDK::AGameStateBase* GameState = Gworld->GameState;
		if (!GameState)
			return;

		SDK::ULevel* PersistentLevel = Gworld->PersistentLevel;
		if (!PersistentLevel)
			return;

		uintptr_t Actors = *(uintptr_t*)((uintptr_t)PersistentLevel + 0x98);
		if (!Actors)
			return;

		int32_t ActorCount = *(int32_t*)((uintptr_t)PersistentLevel + 0xa0);
		if (!ActorCount)
			return;

		//enum class EItemBoxType : uint8
		//{
		//	None = 0,
		//	Furniture = 1,
		//	Weapon = 2,
		//	Cloth = 3,
		//	Item = 4,
		//	EItemBoxType_MAX = 5,
		//};

		if (c_menu::s_vars::a_fov)
		{
			DrawCircle(ImVec2(ScreenCenter.X, ScreenCenter.Y), c_menu::s_vars::a_fovsize, ImColor(255, 255, 255, 255), 1.f);
		}

		if (c_menu::s_vars::speedHack)
		{
			SelfPlayerCharacter->CustomTimeDilation = c_menu::s_vars::speedHackValue;
		}
		else
		{
			SelfPlayerCharacter->CustomTimeDilation = 1.f;
		}

		if (c_menu::s_vars::noclip) {
			SelfPlayerCharacter->bActorEnableCollision = false;
		}
		else {
			SelfPlayerCharacter->bActorEnableCollision = true;
		}

		static bool ResetFly = false;

		if (c_menu::s_vars::Fly)
		{
			SelfPlayerCharacter->SetReplicateMovement(false);
			SelfPlayerCharacter->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Flying;
			ResetFly = true;
		}
		else if (ResetFly)
		{
			SelfPlayerCharacter->CharacterMovement->MovementMode = SDK::EMovementMode::MOVE_Falling;
			SelfPlayerCharacter->SetReplicateMovement(true);
			ResetFly = false;
		}

		for (std::int32_t i = 0; i < ActorCount; i++)
		{
			SDK::AActor* Actor = *(SDK::AActor**)(Actors + i * sizeof(uintptr_t));
			if (!Actor)
				continue;

			if (Actor->IsA(SDK::ALootItemBox::StaticClass()))
			{
				SDK::ALootItemBox* LootBase = (SDK::ALootItemBox*)Actor;
				if (!LootBase)
					continue;

				SDK::FVector2D LootBase2D;
				auto Grenaade = SelfPlayerController->ProjectWorldLocationToScreen((LootBase->K2_GetActorLocation()), &LootBase2D, true);

				SDK::FVector Origin, Extent;
				LootBase->GetActorBounds(true, &Origin, &Extent, false);

				SDK::FVector2D TopScreen, BottomScreen;
				SDK::FVector TopWorld = Origin + SDK::FVector(0, 0, Extent.Z);
				SDK::FVector BottomWorld = Origin - SDK::FVector(0, 0, Extent.Z);

				if (!SelfPlayerController->ProjectWorldLocationToScreen(TopWorld, &TopScreen, true) ||
					!SelfPlayerController->ProjectWorldLocationToScreen(BottomWorld, &BottomScreen, true))
					continue;

				float BoxHeight = BottomScreen.Y - TopScreen.Y;
				float BoxWidth = BoxHeight;

				ImColor DynColor = ImColor(0, 0, 255);
				float DistanceToScale = (SelfPlayerCharacter->GetDistanceTo(LootBase) / 100.f);

				if (c_menu::s_vars::vacuum)
				{
					if (GetAsyncKeyState(c_menu::s_vars::vacL) & 0x8000)
					{
						VacuumLoot(LootBase, SelfPlayerCharacter);
					}
				}


				if (c_menu::s_vars::espBoxI)
				{
					DrawCorneredBox(TopScreen.X - (BoxWidth / 2), TopScreen.Y, BoxWidth, BoxHeight, DynColor, 1.75);
				}

				if (c_menu::s_vars::tracerI)
				{
					DrawLine({ ScreenCenter.X, Screen.Y }, { BottomScreen.X, BottomScreen.Y }, DynColor, 1.8);
				}

				if (c_menu::s_vars::showNameI)
				{
					std::string ItemName = LootBase->GetName();

					std::replace(ItemName.begin(), ItemName.end(), '_', ' ');
					ItemName = std::regex_replace(ItemName, std::regex("BP "), "");

					size_t c_pos = ItemName.find(" C ");
					if (c_pos != std::string::npos) {
						ItemName = ItemName.substr(0, c_pos);
					}

					/*ItemBoxType__Normal = 0,
					ItemBoxType__Single = 1,
					ItemBoxType__WorldSavedTAS = 2,
					ItemBoxType__DeadBody = 3,
					ItemBoxType__TAS = 4,
					ItemBoxType__TASFacility = 5,
					ItemBoxType__WeightBox = 6,
					ItemBoxType__DeadwayDrop = 7,
					ItemBoxType__MonsterDrop = 8,
					ItemBoxType__ItemBoxType_MAX = 9,*/

					DrawOutlinedText(ItemName.c_str(), { BottomScreen.X, BottomScreen.Y }, DynColor, TRUE, DistanceToScale, 0);
				}

				if (c_menu::s_vars::showDistanceI)
				{
					std::string CorrectDistance = std::to_string(int(SelfPlayerCharacter->GetDistanceTo(LootBase) / 100.f)) + "m.";
					DrawOutlinedText(CorrectDistance.c_str(), { BottomScreen.X, BottomScreen.Y }, DynColor, TRUE, DistanceToScale, 1);
				}
			}

			if (Actor->IsA(SDK::AZombieCharacter::StaticClass()))
			{
				SDK::AZombieCharacter* ZombieBase = (SDK::AZombieCharacter*)Actor;
				if (!ZombieBase)
					continue;
				SDK::FVector2D ZombieBase2D;
				auto Grenaade = SelfPlayerController->ProjectWorldLocationToScreen((ZombieBase->K2_GetActorLocation()), &ZombieBase2D, true);
				auto isDeadZ = ZombieBase->IsDead();

				if (!isDeadZ)
				{
					if (c_menu::s_vars::vacuum)
					{
						if (GetAsyncKeyState(c_menu::s_vars::vacZ) & 0x8000)
						{
							Vacuum(ZombieBase, SelfPlayerCharacter);
						}
					}

					SDK::FVector Origin, Extent;
					ZombieBase->GetActorBounds(true, &Origin, &Extent, false);

					auto LevelZ = std::to_string(ZombieBase->MonsterId);
					LevelZ = LevelZ.substr(LevelZ.size() - 2);

					if (LevelZ.size() == 2 && LevelZ[0] == '0' && LevelZ[1] != '0') {
						LevelZ.erase(0, 1);
					}

					LevelZ += " LVL";

					SDK::FVector2D TopScreen, BottomScreen;
					SDK::FVector TopWorld = Origin + SDK::FVector(0, 0, Extent.Z);
					SDK::FVector BottomWorld = Origin - SDK::FVector(0, 0, Extent.Z);

					if (!SelfPlayerController->ProjectWorldLocationToScreen(TopWorld, &TopScreen, true) ||
						!SelfPlayerController->ProjectWorldLocationToScreen(BottomWorld, &BottomScreen, true))
						continue;

					float BoxHeight = BottomScreen.Y - TopScreen.Y;
					float BoxWidth = BoxHeight / 2.0f;

					ImColor DynColor = ImColor(0, 255, 0);
					float DistanceToScale = (SelfPlayerCharacter->GetDistanceTo(ZombieBase) / 100.f);

					if (c_menu::s_vars::freezeZombie)
					{
						ZombieBase->CustomTimeDilation = 0.f;
					}
					else
					{
						ZombieBase->CustomTimeDilation = 1.f;
					}

					if (c_menu::s_vars::espBoxZ)
					{
						DrawCorneredBox(TopScreen.X - (BoxWidth / 2), TopScreen.Y, BoxWidth, BoxHeight, DynColor, 1.75);
					}

					if (c_menu::s_vars::skeletonsZ)
					{
						std::vector<int> Spine = { 1, 2, 3, 4, 33, 34 };
						std::vector<int> LeftArm = { 5, 6, 7, 8 };
						std::vector<int> RightArm = { 19, 20, 21, 22 };
						std::vector<int> LeftLeg = { 1, 36, 37, 38 };
						std::vector<int> RightLeg = { 1, 40, 41, 42 };

						std::vector<std::vector<int>> SkeletonVec = {
							Spine,
							LeftArm,
							RightArm,
							LeftLeg,
							RightLeg
						};

						for (std::vector<int>& BodyPart : SkeletonVec)
						{
							SDK::FVector2D PrevScreenPosition;

							for (size_t i = 0; i < BodyPart.size(); i++)
							{
								int BoneId = BodyPart.at(i);
								SDK::FVector2D BoneScreenPosition = BoneToScreenLocation(PlayerController, ZombieBase, BoneId);

								if (i != 0)
								{
									if (PrevScreenPosition.X != 0 && PrevScreenPosition.Y != 0 &&
										BoneScreenPosition.X != 0 && BoneScreenPosition.Y != 0)
									{
										DrawLine(
											{ PrevScreenPosition.X, PrevScreenPosition.Y },
											{ BoneScreenPosition.X, BoneScreenPosition.Y },
											DynColor, 1.8f
										);
									}
								}

								PrevScreenPosition = BoneScreenPosition;
							}
						}
					}

					SDK::FVector2D Head = BoneToScreenLocation(PlayerController, ZombieBase, 34);

					if (c_menu::s_vars::tracerZ)
					{
						DrawLine({ ScreenCenter.X, Screen.Y }, { BottomScreen.X, BottomScreen.Y }, DynColor, 1.8);
					}

					if (c_menu::s_vars::headDotZ)
					{
						DrawFilledCircle({ Head.X, Head.Y }, 1.5f, DynColor);
					}

					if (c_menu::s_vars::showNameZ)
					{
						std::string PlayerName = "ZOMBIE" + (" [" + LevelZ + "]");
						DrawOutlinedText(PlayerName.c_str(), { BottomScreen.X, BottomScreen.Y }, DynColor, TRUE, DistanceToScale, 0);
					}

					if (c_menu::s_vars::showDistanceZ)
					{
						std::string CorrectDistance = std::to_string(int(SelfPlayerCharacter->GetDistanceTo(ZombieBase) / 100.f)) + "m.";
						DrawOutlinedText(CorrectDistance.c_str(), { BottomScreen.X, BottomScreen.Y }, DynColor, TRUE, DistanceToScale, 1);
					}

					if (c_menu::s_vars::showHealthZ)
					{
						float BoxHeight = BottomScreen.Y - TopScreen.Y;
						float healthBarX = TopScreen.X;
						float healthBarY = TopScreen.Y;
						float healthBarHeight = BoxHeight;

						DrawHealthBar(
							ImGui::GetForegroundDrawList(),
							ZombieBase,
							healthBarX,
							healthBarY,
							healthBarHeight
						);
					}

					if (c_menu::s_vars::a_enabled && c_menu::s_vars::a_zombie)
					{
						SDK::FRotator AimRotation;
						SDK::FVector MyLocation = SDK::FVector();
						SDK::FRotator MyRotation = SDK::FRotator();
						float ClosestDistance = FLT_MAX;
						SDK::AZombieCharacter* TargerPidor = nullptr;
						float Distance = Distance2D(ScreenCenter, Head);
						if (Distance < ClosestDistance && Distance < c_menu::s_vars::a_fovsize)
						{
							static int boneId = 34;

							TargerPidor = ZombieBase;

							SDK::FVector AimLocation = TargerPidor->mesh->GetSocketLocation(TargerPidor->mesh->GetBoneName(boneId));

							if (!TargerPidor) return;

							MyLocation = SelfPlayerController->PlayerCameraManager->GetCameraLocation();
							MyRotation = SelfPlayerController->PlayerCameraManager->GetCameraRotation();

							AimRotation = MathLib->FindLookAtRotation(MyLocation, AimLocation);

							if (GetAsyncKeyState(c_menu::s_vars::a_bind) & 0x8000)
							{
								DoSilentAim((SDK::AHumanCharacter*)SelfPlayerCharacter, TargerPidor);
								SelfPlayerController->ClientSetRotation(AimRotation, false);
							}
						}
					}
				}
			}

			if (Actor->IsA(SDK::AHumanCharacter::StaticClass()))
			{
				SDK::AHumanCharacter* PlayerCharacter = (SDK::AHumanCharacter*)Actor;
				if (!PlayerCharacter)
					continue;

				SDK::APlayerState* PlayerState = PlayerCharacter->PlayerState;
				auto PlayerTeam = PlayerCharacter->TeamID;
				auto PlayerLevel = PlayerCharacter->GetCurrentLevel();
				if (!PlayerState || SelfPlayerState == PlayerState)
				{
					/*if (c_menu::s_vars::infStamina)
					{
						PlayerCharacter->CurrentStamina = 9999999.f;
						PlayerCharacter->BaseStamina = 9999999.f;
					}
					else 
					{
						PlayerCharacter->BaseStamina = PlayerCharacter->MaxStamina;
					}*/

					continue;
				}

				float DistanceToScale = (SelfPlayerCharacter->GetDistanceTo(PlayerCharacter) / 100.f);

				bool EntityVisible = PlayerController->LineOfSightTo(PlayerCharacter, { 0.f,0.f,0.f }, false);

				ImColor DynColor = ImColor(64, 87, 161);

				if (EntityVisible)
					DynColor = ImColor(240, 60, 30);

				SDK::FVector2D Feet = BoneToScreenLocation(PlayerController, PlayerCharacter, 0);

				SDK::FVector2D Head = BoneToScreenLocation(PlayerController, PlayerCharacter, 52);

				if (!Head.X || !Head.Y)
					continue;

				auto BoxHeight = abs(Head.Y - Feet.Y);
				auto BoxWidth = BoxHeight / 3.f;

				auto isDead = PlayerCharacter->IsDead();

				if (!isDead)
				{
					if (c_menu::s_vars::espBox)
					{
						DrawCorneredBox(Head.X - (BoxWidth / 2), Head.Y, BoxWidth, BoxHeight, DynColor, 1.75);
					}

					if (c_menu::s_vars::skeletons)
					{
						std::vector<int> Spine = { 1, 2, 3, 4, 51, 52 };
						std::vector<int> LeftArm = { 5, 6, 7, 8 };
						std::vector<int> RightArm = { 28, 29, 30, 31 };
						std::vector<int> LeftLeg = { 1, 58, 59, 61};
						std::vector<int> RightLeg = { 1, 64, 65, 67};

						std::vector<std::vector<int>> SkeletonVec = {
							Spine,
							LeftArm,
							RightArm,
							LeftLeg,
							RightLeg,
						};

						for (std::vector<int>& BodyPart : SkeletonVec)
						{
							SDK::FVector2D PrevScreenPosition;

							for (size_t i = 0; i < BodyPart.size(); i++)
							{
								int BoneId = BodyPart.at(i);
								SDK::FVector2D BoneScreenPosition = BoneToScreenLocation(PlayerController, PlayerCharacter, BoneId);

								if (i != 0)
								{
									if (PrevScreenPosition.X != 0 && PrevScreenPosition.Y != 0 &&
										BoneScreenPosition.X != 0 && BoneScreenPosition.Y != 0)
									{
										DrawLine(
											{ PrevScreenPosition.X, PrevScreenPosition.Y },
											{ BoneScreenPosition.X, BoneScreenPosition.Y },
											DynColor, 1.8f
										);
									}
								}

								PrevScreenPosition = BoneScreenPosition;
							}
						}
					}

					if (c_menu::s_vars::tracer)
					{
						DrawLine({ ScreenCenter.X, Screen.Y }, { Feet.X, Feet.Y }, DynColor, 1.8);
					}
					if (c_menu::s_vars::headDot)
					{
						DrawFilledCircle({ Head.X, Head.Y }, 1.5f, DynColor);
					}
					if (c_menu::s_vars::showName)
					{
						std::string PlayerName = PlayerState->GetPlayerName().ToString();
						if (PlayerName == "")
						{
							PlayerName = "Bot";
						}
						else
						{
							PlayerName = PlayerState->GetPlayerName().ToString() + ("[" + std::to_string(PlayerLevel) + "]");
						}

						DrawOutlinedText(PlayerName.c_str(), { Feet.X, Feet.Y }, DynColor, TRUE, DistanceToScale, 0);
					}
					if (c_menu::s_vars::showDistance)
					{
						std::string CorrectDistance = std::to_string(int(SelfPlayerCharacter->GetDistanceTo(PlayerCharacter) / 100.f)) + "m.";
						DrawOutlinedText(CorrectDistance.c_str(), { Feet.X, Feet.Y }, DynColor, TRUE, DistanceToScale, 1);
					}
					if (c_menu::s_vars::showHealth)
					{
						float BoxHeight = Feet.Y - Head.Y;
						float healthBarX = Head.X;
						float healthBarY = Head.Y;
						float healthBarHeight = BoxHeight;

						DrawHealthBar(
							ImGui::GetForegroundDrawList(),
							PlayerCharacter,
							healthBarX,
							healthBarY,
							healthBarHeight
						);
						
					}

					if (c_menu::s_vars::a_enabled && c_menu::s_vars::a_players)
					{
						SDK::FRotator AimRotation;
						SDK::FVector MyLocation = SDK::FVector();
						SDK::FRotator MyRotation = SDK::FRotator();
						float ClosestDistance = FLT_MAX;
						SDK::AHumanCharacter* TargerPidor = nullptr;
						float Distance = Distance2D(ScreenCenter, Head);
						if (Distance < ClosestDistance && Distance < c_menu::s_vars::a_fovsize)
						{
							static int boneId = 52;

							TargerPidor = PlayerCharacter;

							SDK::FVector AimLocation = TargerPidor->mesh->GetSocketLocation(TargerPidor->mesh->GetBoneName(boneId));

							if (!TargerPidor) return;

							MyLocation = SelfPlayerController->PlayerCameraManager->GetCameraLocation();
							MyRotation = SelfPlayerController->PlayerCameraManager->GetCameraRotation();

							AimRotation = MathLib->FindLookAtRotation(MyLocation, AimLocation);

							if (GetAsyncKeyState(c_menu::s_vars::a_bind) & 0x8000)
							{
								SelfPlayerController->ClientSetRotation(AimRotation, false);
							}
						}
					}
				}
			}
		}
	}
};