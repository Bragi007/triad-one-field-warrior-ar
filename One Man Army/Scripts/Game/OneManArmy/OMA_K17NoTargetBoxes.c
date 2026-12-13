// The K-17 gunner sight marks no targets by itself: the recognition boxes made spotting a matter of looking for
// squares instead of looking at the picture. RHS draws the boxes from this handler on every frame; other RHS
// vehicles keep them. Without boxes the stabiliser target capture has nothing to lock on to.
modded class RHS_SightTargetRecognisionInfo
{
	protected bool m_bOMA_NoBoxes;

	override void OnSightADSActivated(IEntity owner, SCR_2DSightsComponent sight)
	{
		super.OnSightADSActivated(owner, sight);

		string prefab = SCR_ResourceNameUtils.GetPrefabName(m_VehicleHullEntity);
		m_bOMA_NoBoxes = prefab.Contains("K17");
	}

	override void OnSightADSPostFrame(IEntity owner, float timeSlice)
	{
		if (m_bOMA_NoBoxes)
			return;

		super.OnSightADSPostFrame(owner, timeSlice);
	}
}
