#pragma once

#include <numbers>

namespace util
{
	static constexpr float pi = std::numbers::pi_v<float>;

	constexpr void CropAngleRange(float& a_angle)
	{
		if (a_angle <= 2 * pi)
		{
			if (a_angle < 0.0F)
			{
				a_angle = std::fmodf(a_angle, 2 * pi) + 2 * pi;
			}
		}
		else
		{
			a_angle = std::fmodf(a_angle, 2 * pi);
		}
	};

	constexpr float RadiansToDegrees(float a_angle)
	{
		return a_angle * 180.0F / pi;
	}

	inline float GetAngleBetween(const RE::PlayerCamera* a_playerCamera, const RE::TESObjectREFR* a_markerRef)
	{
		RE::PlayerCharacter* player = RE::PlayerCharacter::GetSingleton();
		RE::NiPoint3 playerPos = player->GetPosition();

		// Skyrim used this instead, but less precise (don't know why)
		//RE::NiPoint3 markerPos = a_markerRef->GetLookingAtLocation();

		RE::NiPoint3 markerPos = a_markerRef->GetPosition();

		float playerCameraYawAngle = a_playerCamera->GetRuntimeData2().yaw;

		float compassAngle = playerCameraYawAngle;

		if (RE::TESObjectCELL* parentCell = player->GetParentCell())
		{
			compassAngle += parentCell->GetNorthRotation();
		}

		float headingAngle = playerPos.GetHorizontalAngleTo(markerPos);

		CropAngleRange(playerCameraYawAngle);
		CropAngleRange(compassAngle);
		CropAngleRange(headingAngle);

		float angle = headingAngle - playerCameraYawAngle;

		CropAngleRange(angle);

		return angle;
	}

	inline RE::NiPoint3 GetRealPosition(const RE::TESObjectREFR* a_objRef)
	{
		RE::NiPoint3 position = a_objRef->GetPosition();

		if (const RE::TESWorldSpace* worldSpace = a_objRef->GetWorldspace())
		{
			RE::NiPoint3 worldSpaceOffset{ worldSpace->worldMapOffsetData.mapOffsetX,
												  worldSpace->worldMapOffsetData.mapOffsetY,
												  worldSpace->worldMapOffsetData.mapOffsetZ };

			position += worldSpaceOffset * worldSpace->worldMapOffsetData.mapScale;
		}

		return position;
	}

	// Where a marker stands as a traveller sees it. A map mod that raises the world map (Flat World Map Framework) makes
	// the game store the player's custom marker at the raised map's height: read in game 2026-12-19, 180000 units up, so
	// a marker 850 ft away read 8471 ft with an "above you" arrow. No land comes near that, so a marker that far above the
	// player is put back on the ground: the land's height where it is loaded, the player's own height where it is not.
	inline RE::NiPoint3 GetMarkerPosition(const RE::PlayerCharacter* a_player, const RE::TESObjectREFR* a_marker)
	{
		constexpr float noLandIsThisHigh = 100000.0F;

		RE::NiPoint3 playerPos = GetRealPosition(a_player);
		RE::NiPoint3 markerPos = GetRealPosition(a_marker);

		if (markerPos.z - playerPos.z > noLandIsThisHigh)
		{
			RE::NiPoint3 ground = a_marker->GetPosition();
			float landHeight = 0.0F;
			auto* tes = RE::TES::GetSingleton();
			if (tes && tes->GetLandHeight(ground, landHeight) && std::abs(landHeight) < noLandIsThisHigh)
			{
				markerPos.z += landHeight - ground.z;
			}
			else
			{
				markerPos.z = playerPos.z;
			}
		}

		return markerPos;
	}

	inline float GetDistanceBetween(const RE::PlayerCharacter* a_player, const RE::TESObjectREFR* a_marker)
	{
		RE::NiPoint3 playerPos = GetRealPosition(a_player);
		RE::NiPoint3 markerPos = GetMarkerPosition(a_player, a_marker);

		return playerPos.GetDistance(markerPos);
	}

	inline float GetHeightDifferenceBetween(const RE::PlayerCharacter* a_player, const RE::TESObjectREFR* a_marker)
	{
		RE::NiPoint3 playerPos = GetRealPosition(a_player);
		RE::NiPoint3 markerPos = GetMarkerPosition(a_player, a_marker);

		return markerPos.z - playerPos.z;
	}
}