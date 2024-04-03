
inline
void CCash::Reset()
{
	m_Oz.Set(0);
	m_BounusOz.Set(0);
	m_Mileage.Set(0);
}

inline 
void CCash::SetCash(int iRemainOz, int iBounusOz, int iMileage)
{
	m_Oz.Set(iRemainOz);
	m_BounusOz.Set(iBounusOz);
	m_Mileage.Set(iMileage);

	return ;
}