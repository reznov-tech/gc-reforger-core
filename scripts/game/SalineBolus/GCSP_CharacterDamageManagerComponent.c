modded class SCR_CharacterDamageManagerComponent
{
	[RplProp()]
	protected float m_fGCSP_DeliveredFraction;

	//------------------------------------------------------------------------------------------------
	float GCSP_GetDeliveredFraction()
	{
		return m_fGCSP_DeliveredFraction;
	}

	//------------------------------------------------------------------------------------------------
	void GCSP_SetDeliveredFraction(float fraction)
	{
		if (m_fGCSP_DeliveredFraction == fraction)
			return;

		m_fGCSP_DeliveredFraction = fraction;
		Replication.BumpMe();
	}
}
