/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2018 Natale Patriciello <natale.patriciello@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 */
#ifndef BWPMANAGERALGORITHM_H
#define BWPMANAGERALGORITHM_H

#include <ns3/object.h>
#include <ns3/eps-bearer.h>

namespace ns3 {

/**
 * \ingroup bwp
 * \brief Interface for a Bwp selection algorithm based on the bearer
 *
 *
 * At the moment, we provide only a static algorithm that has to be configured
 * before the simulation starts (BwpManagerAlgorithmStatic).
 *
 *
 * \section bwp_manager_conf Configuration
 *
 * The algorithm can be set, before the scenario creation, through the
 * helper method NrHelper::SetGnbBwpManagerAlgorithmTypeId(). It is
 * also possible to set attributes, through NrHelper::SetGnbBwpManagerAlgorithmAttribute().
 *
 * For the UE, the methods to use are, respectively, NrHelper::SetUeBwpManagerAlgorithmTypeId()
 * and NrHelper::SetUeBwpManagerAlgorithmAttribute().
 *
 *
 * \see GetBwpForEpsBearer
 * \see BwpManagerAlgorithmStatic
 */
class BwpManagerAlgorithm : public Object
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithm () = default;
  /**
    * ~BwpManagerAlgorithm
    */
  virtual ~BwpManagerAlgorithm () override = default;
  /**
   * \brief Get the bandwidth part id for the Qci specified
   * \param v the qci
   * \return the bwp id that the algorithm selects for the qci specified
   */
  virtual uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const = 0;

  virtual void RandomSwitch () = 0;
  
  virtual void Run () = 0;

  virtual void Init () = 0;
};

/**
 * \ingroup bwp
 * \brief The BwpManagerAlgorithmStatic class
 *
 * A static manager: it gets the association through a series of Attributes.
 */
class BwpManagerAlgorithmStatic : public BwpManagerAlgorithm
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithmStatic () = default;
  /**
    * \brief deconstructor
    */
  virtual ~BwpManagerAlgorithmStatic () override = default;

  // inherited
  virtual uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const override;
  
  void RandomSwitch ();
  
  void Run ();

  void Init ();

  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVoiceBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VOICE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVoiceBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VOICE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNonConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NON_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNonConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NON_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNmcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NMC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNmcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NMC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetImsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_IMS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetImsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_IMS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpOpBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_OPERATOR] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpOpBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_OPERATOR);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VOICE_VIDEO_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VOICE_VIDEO_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpPremiumBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_PREMIUM] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpPremiumBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpDefaultBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_DEFAULT] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpDefaultBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_DEFAULT);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDelaySignalBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DELAY_SIGNAL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDelaySignalBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DELAY_SIGNAL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDataBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DATA] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDataBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DATA);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNgbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNgbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetLowLatEmbbBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_LOW_LAT_EMBB] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetLowLatEmbbBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_LOW_LAT_EMBB);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutSmallBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_SMALL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutSmallBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_SMALL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutLargeBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_LARGE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutLargeBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_LARGE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetItsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ITS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetItsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ITS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetElectricityBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ELECTRICITY] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetElectricityBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ELECTRICITY);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering1Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering1Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering2Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING2] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering2Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING2);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering3Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING3] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering3Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING3);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering4Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING4] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering4Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING4);
  }


private:
  /**
   * \brief Map between QCI and BWP
   */
  std::unordered_map <uint8_t, uint8_t> m_qciToBwpMap;
};

class BwpManagerAlgorithmRlCentral : public BwpManagerAlgorithm
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithmRlCentral () = default;
  /**
    * \brief deconstructor
    */
  virtual ~BwpManagerAlgorithmRlCentral () override = default;

  // inherited
   uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const override;

  void RandomSwitch ();
  
  void Run ();

  void Init ();

  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVoiceBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VOICE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVoiceBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VOICE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNonConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NON_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNonConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NON_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNmcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NMC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNmcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NMC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetImsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_IMS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetImsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_IMS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpOpBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_OPERATOR] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpOpBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_OPERATOR);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VOICE_VIDEO_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VOICE_VIDEO_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpPremiumBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_PREMIUM] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpPremiumBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpDefaultBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_DEFAULT] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpDefaultBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_DEFAULT);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDelaySignalBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DELAY_SIGNAL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDelaySignalBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DELAY_SIGNAL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDataBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DATA] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDataBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DATA);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNgbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNgbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetLowLatEmbbBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_LOW_LAT_EMBB] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetLowLatEmbbBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_LOW_LAT_EMBB);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutSmallBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_SMALL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutSmallBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_SMALL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutLargeBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_LARGE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutLargeBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_LARGE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetItsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ITS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetItsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ITS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetElectricityBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ELECTRICITY] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetElectricityBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ELECTRICITY);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering1Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering1Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering2Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING2] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering2Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING2);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering3Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING3] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering3Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING3);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering4Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING4] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering4Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING4);
  }
  /**
   * \return No. of States
   */

  std::string GetSwitchBwpIds () const;

  void SetSwitchBwpIds (std::string SwitchBwpIds);

  uint32_t GetBwpIdSelected () const;

  void SetBwpIdSelected (uint32_t m_BwpIdSelected);

  uint8_t m_BwpIdSelected;
  std::string m_SwitchBwpIds;

private:
  /**
   * \brief Map between QCI and BWP
   */
  std::unordered_map <uint8_t, uint8_t> m_qciToBwpMap;
};


class BwpManagerAlgorithmMab : public BwpManagerAlgorithm
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithmMab () = default;
  /**
    * \brief deconstructor
    */
  virtual ~BwpManagerAlgorithmMab () override = default;

  // inherited
   uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const override;

  void RandomSwitch ();
  
  void Run ();

  void Init ();

  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVoiceBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VOICE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVoiceBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VOICE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNonConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NON_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNonConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NON_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNmcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NMC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNmcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NMC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetImsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_IMS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetImsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_IMS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpOpBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_OPERATOR] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpOpBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_OPERATOR);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VOICE_VIDEO_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VOICE_VIDEO_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpPremiumBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_PREMIUM] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpPremiumBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpDefaultBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_DEFAULT] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpDefaultBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_DEFAULT);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDelaySignalBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DELAY_SIGNAL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDelaySignalBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DELAY_SIGNAL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDataBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DATA] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDataBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DATA);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNgbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNgbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetLowLatEmbbBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_LOW_LAT_EMBB] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetLowLatEmbbBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_LOW_LAT_EMBB);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutSmallBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_SMALL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutSmallBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_SMALL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutLargeBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_LARGE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutLargeBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_LARGE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetItsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ITS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetItsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ITS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetElectricityBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ELECTRICITY] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetElectricityBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ELECTRICITY);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering1Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering1Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering2Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING2] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering2Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING2);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering3Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING3] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering3Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING3);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering4Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING4] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering4Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING4);
  }
  /**
   * \return No. of States
   */
  double GetMetricValue () const;

  void SetMetricValue (double MetricValue);

  double GetEpsilonValue () const;

  void SetEpsilonValue (double Epsilon);

  uint32_t GetNa () const;

  void SetNa (uint32_t Na);

  std::string GetSwitchBwpIds () const;

  void SetSwitchBwpIds (std::string SwitchBwpIds);

 void split(std::string s, std::string del);


  double m_metricvalue;
  double m_epsilon;
  uint32_t m_Na;
  int size;
  uint8_t BwpIdSelected;
	//uint32_t LteData;
	//double dataRateLte;
	//uint32_t WifiData;
	//double dataRateWifi;
  double epsilon;
  int trackAction;
  std::string m_SwitchBwpIds;
  std::vector<uint8_t> BwpIdList{};
  std::vector<double> QMab{};
  std::vector<double> NMab{};
  std::vector<double> ActionsMab{};



private:
  /**
   * \brief Map between QCI and BWP
   */
  std::unordered_map <uint8_t, uint8_t> m_qciToBwpMap;
};

class BwpManagerAlgorithmMabv2 : public BwpManagerAlgorithm
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithmMabv2 () = default;
  /**
    * \brief deconstructor
    */
  virtual ~BwpManagerAlgorithmMabv2 () override = default;

  // inherited
   uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const override;

  void RandomSwitch ();
  
  void Run ();

  void Init ();

  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVoiceBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VOICE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVoiceBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VOICE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNonConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NON_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNonConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NON_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNmcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NMC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNmcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NMC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetImsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_IMS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetImsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_IMS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpOpBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_OPERATOR] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpOpBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_OPERATOR);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VOICE_VIDEO_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VOICE_VIDEO_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpPremiumBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_PREMIUM] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpPremiumBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpDefaultBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_DEFAULT] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpDefaultBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_DEFAULT);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDelaySignalBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DELAY_SIGNAL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDelaySignalBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DELAY_SIGNAL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDataBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DATA] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDataBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DATA);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNgbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNgbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetLowLatEmbbBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_LOW_LAT_EMBB] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetLowLatEmbbBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_LOW_LAT_EMBB);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutSmallBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_SMALL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutSmallBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_SMALL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutLargeBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_LARGE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutLargeBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_LARGE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetItsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ITS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetItsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ITS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetElectricityBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ELECTRICITY] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetElectricityBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ELECTRICITY);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering1Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering1Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering2Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING2] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering2Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING2);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering3Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING3] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering3Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING3);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering4Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING4] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering4Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING4);
  }
  /**
   * \return No. of States
   */
  double GetMetricValue () const;

  void SetMetricValue (double MetricValue);

  double GetEpsilonValue () const;

  void SetEpsilonValue (double Epsilon);

  uint32_t GetNa () const;

  void SetNa (uint32_t Na);

  uint32_t GetChosenAction () const;

  void SetChosenAction (uint32_t Action);

  std::string GetSwitchBwpIds () const;

  void SetSwitchBwpIds (std::string SwitchBwpIds);

 void split(std::string s, std::string del);
 
  uint32_t GetBwpIdSelected () const;

  void SetBwpIdSelected (uint32_t m_BwpIdSelected);

  uint8_t m_BwpIdSelected;


  double m_metricvalue;
  double m_epsilon;
  uint32_t m_Na;
  int size;
  uint8_t BwpIdSelected;
	//uint32_t LteData;
	//double dataRateLte;
	//uint32_t WifiData;
	//double dataRateWifi;
  double epsilon;
  uint32_t trackAction;
  std::string m_SwitchBwpIds;
  std::vector<uint8_t> BwpIdList{};
  std::vector<double> QMab{};
  std::vector<double> NMab{};
  std::vector<double> ActionsMab{};



private:
  /**
   * \brief Map between QCI and BWP
   */
  std::unordered_map <uint8_t, uint8_t> m_qciToBwpMap;
};



class BwpManagerAlgorithmQL : public BwpManagerAlgorithm
{
public:
  /**
   * \brief GetTypeId
   * \return The TypeId of the object
   */
  static TypeId GetTypeId ();

  /**
   * \brief constructor
   */
  BwpManagerAlgorithmQL () = default;
  /**
    * \brief deconstructor
    */
  virtual ~BwpManagerAlgorithmQL () override = default;

  // inherited
   uint8_t GetBwpForEpsBearer (const EpsBearer::Qci &v) const override;

  void RandomSwitch ();
  
  void Run ();

  void Init ();

  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVoiceBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VOICE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVoiceBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VOICE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNonConvVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NON_CONV_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNonConvVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NON_CONV_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNmcPttBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_NMC_PUSH_TO_TALK] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNmcPttBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_NMC_PUSH_TO_TALK);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcVideoBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_MC_VIDEO] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcVideoBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_MC_VIDEO);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetGbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::GBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetGbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::GBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetImsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_IMS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetImsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_IMS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpOpBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_OPERATOR] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpOpBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_OPERATOR);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoGamingBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VOICE_VIDEO_GAMING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoGamingBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VOICE_VIDEO_GAMING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpPremiumBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_PREMIUM] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpPremiumBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetVideoTcpDefaultBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_VIDEO_TCP_DEFAULT] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetVideoTcpDefaultBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_VIDEO_TCP_DEFAULT);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDelaySignalBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DELAY_SIGNAL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDelaySignalBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DELAY_SIGNAL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMcDataBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_MC_DATA] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMcDataBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_MC_DATA);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetNgbrV2xBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_V2X] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetNgbrV2xBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_V2X);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetLowLatEmbbBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_LOW_LAT_EMBB] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetLowLatEmbbBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_LOW_LAT_EMBB);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutSmallBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_SMALL] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutSmallBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_SMALL);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetDiscreteAutLargeBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_DISCRETE_AUT_LARGE] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetDiscreteAutLargeBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_DISCRETE_AUT_LARGE);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetItsBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ITS] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetItsBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ITS);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetElectricityBwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::DGBR_ELECTRICITY] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetElectricityBwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::DGBR_ELECTRICITY);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering1Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering1Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering2Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING2] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering2Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING2);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering3Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING3] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering3Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING3);
  }
  /**
   * \brief Set BWP index of the QCI in the function name
   * \param bwpIndex Bwp Index to be assigned to the selected QCI
   */
  void SetMetering4Bwp (uint8_t bwpIndex)
  {
    m_qciToBwpMap[EpsBearer::NGBR_NRT_METERING4] = bwpIndex;
  }
  /**
   * \brief Get the BWP index of the QCI in the function name
   * \return the BWP index of the selected QCI
   */
  uint8_t GetMetering4Bwp () const
  {
    return m_qciToBwpMap.at (EpsBearer::NGBR_NRT_METERING4);
  }
  /**
   * \return No. of States
   */
  double GetMetricValue () const;

  void SetMetricValue (double MetricValue);

  double GetEpsilonValue () const;

  void SetEpsilonValue (double Epsilon);

  double GetGamaValue () const;

  void SetGamaValue (double Gama);

  double GetAlphaValue () const;

  void SetAlphaValue (double Alpha);

  uint32_t GetNa () const;

  void SetNa (uint32_t Na);

  uint32_t GetNStates () const;

  void SetNStates (uint32_t NStates);

  std::string GetStateAction () const;

  void SetStateAction (std::string StateAction);

  std::string GetSwitchBwpIds () const;

  void SetSwitchBwpIds (std::string SwitchBwpIds);

 std::vector<double> split(std::string s, std::string del);

 int VerifyState (double avgSinr);

 void UpdateQMatrix();

 double GetMinAction (int state, char option);

 int ChooseAction();

  double m_metricvalue;
  double m_epsilon;
  double m_gama;
  double m_alpha;
  uint32_t m_Na;
  uint32_t m_NStates;
  
  int size;
  uint8_t BwpIdSelected;
  int current_state;
  int current_action;
  int old_state;
  double cost;
  double epsilon;
  int trackAction;
  uint32_t NStates;
  
  std::string m_SwitchBwpIds;
  std::string m_StateAction;
  std::vector<double> BwpIdList{};
  std::vector<double> QMab{};
  std::vector<double> NMab{};
  std::vector<double> ActionsMab{};
  std::vector<std::vector<double>> QQL;
  //std::vector<std::vector<double>> NQL;
  //std::vector<std::vector<double>> ActionsQL;
  //std::vector<std::vector<int>> QQL;


private:
  /**
   * \brief Map between QCI and BWP
   */
  std::unordered_map <uint8_t, uint8_t> m_qciToBwpMap;
};



} // namespace ns3
#endif // BWPMANAGERALGORITHM_H
