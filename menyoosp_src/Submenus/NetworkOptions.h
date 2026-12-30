#pragma once

// Network (session) menu, adapted from OptiMenu's network / protections pages.
namespace sub
{
	void NetworkSub_();
	void NetworkPlayerSub_();
	void ProtectionsSub_();
	void SpawnerSub_();
	void WorldSub_();
	void NetworkTick(); // call once per frame
}
