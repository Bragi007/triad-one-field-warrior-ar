// Ep3: the identifying side holds this action on the captured officer, alive or dead. The first
// success announces it to everyone through Lite Lobby's notice and switches the action off for all
// machines; the server's switch-off is engine-replicated, so late joiners never see the prompt.
class OMA_IdentifyOfficerAction : ScriptedUserAction
{
	[Attribute("RHS_USAF", UIWidgets.EditBox, "Faction key of the side that may identify the officer.")]
	protected FactionKey m_sIdentifyingFaction;

	[Attribute("Офицер США опознан. Победа НАТО", UIWidgets.EditBox, "Notice shown to every player on identification.")]
	protected string m_sMessage;

	protected bool m_bIdentified;

	//------------------------------------------------------------------------------------------------
	override void Init(IEntity pOwnerEntity, GenericComponent pManagerComponent)
	{
		if (!Replication.IsServer())
			return;

		// Identification is possible after death only while the body exists; the garbage
		// system would otherwise remove it minutes after the kill.
		SCR_DamageManagerComponent damage = SCR_DamageManagerComponent.GetDamageManager(pOwnerEntity);
		if (damage)
			damage.GetOnDamageStateChanged().Insert(OnOwnerDamageState);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnOwnerDamageState(EDamageState state)
	{
		if (state != EDamageState.DESTROYED)
			return;

		IEntity owner = GetOwner();
		if (!owner)
			return;

		SCR_GarbageSystem garbage = SCR_GarbageSystem.GetByEntityWorld(owner);
		if (garbage)
			garbage.UpdateBlacklist(owner, true);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBeShownScript(IEntity user)
	{
		if (!user || user == GetOwner())
			return false;

		return IsIdentifyingSide(user);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		return CanBeShownScript(user);
	}

	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		// The client's view of the user's side is not trusted; the server decides once.
		if (!Replication.IsServer() || m_bIdentified || !IsIdentifyingSide(pUserEntity))
			return;

		m_bIdentified = true;
		SetActionEnabled_S(false);

		LL_LobbyManager lobby = LL_LobbyManager.GetInstance();
		if (lobby)
			lobby.BroadcastAdminMessage_S(m_sMessage);

		int playerId = GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(pUserEntity);
		Print(string.Format("[OFW] Officer identified by player %1 (%2)", playerId, GetGame().GetPlayerManager().GetPlayerName(playerId)), LogLevel.NORMAL);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsIdentifyingSide(IEntity user)
	{
		FactionAffiliationComponent affiliation = FactionAffiliationComponent.Cast(user.FindComponent(FactionAffiliationComponent));
		return affiliation && affiliation.GetAffiliatedFactionKey() == m_sIdentifyingFaction;
	}
}
