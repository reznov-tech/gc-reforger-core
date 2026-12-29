modded class SCR_SalineDamageEffect : SCR_DotDamageEffect
{
	protected IEntity m_GCSP_Bag;
	protected float m_fGCSP_LastPublished;

	//------------------------------------------------------------------------------------------------
	void GCSP_Squeeze(SCR_CharacterDamageManagerComponent manager, IEntity bag, float timeSlice, float holdDuration)
	{
		float remaining = GetMaxDuration() - GetCurrentDuration();
		if (holdDuration <= 0 || remaining <= 0 || GetMaxDuration() <= holdDuration)
			return;

		// The regular tick already delivers one second of fluid per second.
		// Supply only the difference while held. DealDot advances the same capped timer.
		m_GCSP_Bag = bag;
		float extra = timeSlice * (GetMaxDuration() / holdDuration - 1);
		DealDot(Math.Min(extra, remaining), manager);
	}

	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(float timeSlice, SCR_ExtendedDamageManagerComponent dmgManager)
	{
		super.EOnFrame(timeSlice, dmgManager);
		if (!Replication.IsServer() || GetMaxDuration() <= 0)
			return;

		float elapsed = GetCurrentDuration();
		if (elapsed >= GetMaxDuration() || elapsed - m_fGCSP_LastPublished < 0.9)
			return;

		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(dmgManager);
		if (manager)
			manager.GCSP_SetDeliveredFraction(elapsed / GetMaxDuration());

		m_fGCSP_LastPublished = elapsed;
	}

	//------------------------------------------------------------------------------------------------
	override void OnEffectRemoved(SCR_ExtendedDamageManagerComponent dmgManager)
	{
		super.OnEffectRemoved(dmgManager);
		if (!Replication.IsServer())
			return;

		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(dmgManager);
		if (!manager)
			return;

		manager.GCSP_SetDeliveredFraction(0);
		if (!m_GCSP_Bag || GetCurrentDuration() < GetMaxDuration())
			return;

		SCR_SalineStorageComponent storage = SCR_SalineStorageComponent.Cast(manager.GetOwner().FindComponent(SCR_SalineStorageComponent));
		if (!storage)
			return;

		for (int i, count = storage.GetSlotsCount(); i < count; i++)
		{
			if (storage.Get(i) == m_GCSP_Bag)
			{
				storage.m_SalineMovedCallback.GCSP_FinishBag(m_GCSP_Bag);
				return;
			}
		}
	}
}
