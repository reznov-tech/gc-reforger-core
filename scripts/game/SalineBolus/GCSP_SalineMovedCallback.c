modded class SCR_SalineMovedCallback
{
	//------------------------------------------------------------------------------------------------
	//! Use ACE's normal litter and deletion path. The original timer tolerates a deleted item.
	void GCSP_FinishBag(notnull IEntity bag)
	{
		DestroySalineBag(bag);
	}
}
