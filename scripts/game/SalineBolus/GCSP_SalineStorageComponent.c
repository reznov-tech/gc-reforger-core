modded class SCR_SalineStorageComponent
{
	protected IEntity m_GCSP_Visual;

	//------------------------------------------------------------------------------------------------
	override void OnAddedToSlot(IEntity item, int slotID)
	{
		super.OnAddedToSlot(item, slotID);
		if (!System.IsConsoleApp())
			GetGame().GetCallqueue().Call(GCSP_ShowBag, item, slotID);
	}

	//------------------------------------------------------------------------------------------------
	protected void GCSP_ShowBag(IEntity item, int slotID)
	{
		if (!item || Get(slotID) != item || !item.GetParent() || item.GetPivot() == -1)
			return;

		Resource model = Resource.Load("{E6E83E5ED49B9DE5}Assets/Items/Medicine/SalineBag_01/SalineBag_US_01/SalineBag_US_01.xob");
		if (!model || !model.IsValid())
			return;

		if (m_GCSP_Visual)
			delete m_GCSP_Visual;

		m_GCSP_Visual = GetGame().SpawnEntity(GenericEntity, item.GetWorld());
		if (!m_GCSP_Visual)
			return;

		vector fit[4];
		// Keep the clear face of the bag outward on the mirrored upper-arm bones.
		if (SCR_SalineBagStorageSlot.Cast(GetSlot(slotID)).GetAssociatedHZGroup() == ECharacterHitZoneGroup.LEFTARM)
		{
			fit[0] = "0 0 1";
			fit[1] = "-1 0 0";
			fit[2] = "0 -1 0";
			fit[3] = "-0.085 0.15 -0.02";
		}
		else
		{
			fit[0] = "0 0 1";
			fit[1] = "1 0 0";
			fit[2] = "0 1 0";
			fit[3] = "0.085 -0.15 -0.02";
		}

		m_GCSP_Visual.SetObject(model.GetResource().ToVObject(), "");
		item.GetParent().AddChild(m_GCSP_Visual, item.GetPivot());
		m_GCSP_Visual.SetLocalTransform(fit);
		m_GCSP_Visual.SetFlags(EntityFlags.VISIBLE);
		m_GCSP_Visual.Update();
	}

	//------------------------------------------------------------------------------------------------
	override void OnRemovedFromSlot(IEntity item, int slotID)
	{
		super.OnRemovedFromSlot(item, slotID);
		if (m_GCSP_Visual)
			delete m_GCSP_Visual;
	}

	//------------------------------------------------------------------------------------------------
	//! Two arm slots still share one infusion. Recheck when treatment completes.
	override bool AddSalineBagToSlot(IEntity target, ECharacterHitZoneGroup eHitZoneGroup, IEntity salineBag, float itemRegenerationDuration)
	{
		if (!target)
			return false;

		SCR_SalineStorageComponent storage = SCR_SalineStorageComponent.Cast(target.FindComponent(SCR_SalineStorageComponent));
		if (!storage)
			return false;

		bool hasSlot;
		for (int i, count = storage.GetSlotsCount(); i < count; i++)
		{
			SCR_SalineBagStorageSlot slot = SCR_SalineBagStorageSlot.Cast(storage.GetSlot(i));
			if (!slot)
				continue;

			if (slot.GetAttachedEntity())
				return false;

			if (slot.GetAssociatedHZGroup() == eHitZoneGroup)
				hasSlot = true;
		}

		if (!hasSlot)
			return false;

		return super.AddSalineBagToSlot(target, eHitZoneGroup, salineBag, itemRegenerationDuration);
	}
}
