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
#include "bwp-manager-algorithm.h"
#include "nr-gnb-phy.h" //TODO add correct library  or remove this one if necessary
#include "ns3/config-store.h"
#include "ns3/core-module.h"
#include "ns3/energy-source-container.h"
#include "ns3/basic-energy-source-helper.h"
#include "ns3/nr-energy-helper.h"
#include "ns3/nr-radio-energy-model-enb-helper.h"


namespace ns3 {

NS_LOG_COMPONENT_DEFINE ("BwpManagerAlgorithm");
NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithm);

TypeId
BwpManagerAlgorithm::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithm")
    .SetParent<ObjectBase> ()
    .SetGroupName ("nr")
  ;
  return tid;
}

NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithmStatic);

#define DECLARE_ATTR(NAME,DESC,GETTER,SETTER)                              \
  .AddAttribute (NAME,                                                     \
                 DESC,                                                     \
                 UintegerValue (0),                                        \
                 MakeUintegerAccessor (&BwpManagerAlgorithmStatic::GETTER, \
                                       &BwpManagerAlgorithmStatic::SETTER),\
                 MakeUintegerChecker<uint8_t> (0, 9))

TypeId
BwpManagerAlgorithmStatic::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithmStatic")
    .SetParent<BwpManagerAlgorithm> ()
    .SetGroupName ("nr")
    .AddConstructor<BwpManagerAlgorithmStatic> ()
    DECLARE_ATTR ("GBR_CONV_VOICE",
                  "BWP index to which flows of this Qci type should be forwarded.",
                  GetConvVoiceBwp,
                  SetConvVoiceBwp)
    DECLARE_ATTR ("GBR_CONV_VIDEO",
                  "BWP index to which flows of GBR_CONV_VIDEO Qci type should be forwarded.",
                  GetConvVideoBwp,
                  SetConvVideoBwp)
    DECLARE_ATTR ("GBR_GAMING",
                  "BWP index to which flows of GBR_GAMING Qci type should be forwarded.",
                  GetGamingBwp,
                  SetGamingBwp)
    DECLARE_ATTR ("GBR_NON_CONV_VIDEO",
                  "BWP index to which flows of GBR_NON_CONV_VIDEO Qci type should be forwarded.",
                  GetNonConvVideoBwp,
                  SetNonConvVideoBwp)
    DECLARE_ATTR ("GBR_MC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_MC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetMcPttBwp,
                  SetMcPttBwp)
    DECLARE_ATTR ("GBR_NMC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_NMC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetNmcPttBwp,
                  SetNmcPttBwp)
    DECLARE_ATTR ("GBR_MC_VIDEO",
                  "BWP index to which flows of GBR_MC_VIDEO Qci type should be forwarded.",
                  GetMcVideoBwp,
                  SetMcVideoBwp)
    DECLARE_ATTR ("GBR_V2X",
                  "BWP index to which flows of GBR_V2X Qci type should be forwarded.",
                  GetGbrV2xBwp,
                  SetGbrV2xBwp)
    DECLARE_ATTR ("NGBR_IMS",
                  "BWP index to which flows of NGBR_IMS Qci type should be forwarded.",
                  GetImsBwp,
                  SetImsBwp)
    DECLARE_ATTR ("NGBR_VIDEO_TCP_OPERATOR",
                  "BWP index to which flows of NGBR_VIDEO_TCP_OPERATOR Qci type should be forwarded.",
                  GetVideoTcpOpBwp,
                  SetVideoTcpOpBwp)
    DECLARE_ATTR ("NGBR_VOICE_VIDEO_GAMING",
                  "BWP index to which flows of NGBR_VOICE_VIDEO_GAMING Qci type should be forwarded.",
                  GetVideoGamingBwp,
                  SetVideoGamingBwp)
    DECLARE_ATTR ("NGBR_VIDEO_TCP_PREMIUM",
                  "BWP index to which flows of NGBR_VIDEO_TCP_PREMIUM Qci type should be forwarded.",
                  GetVideoTcpPremiumBwp,
                  SetVideoTcpPremiumBwp)
    DECLARE_ATTR ("NGBR_VIDEO_TCP_DEFAULT",
                  "BWP index to which flows of NGBR_VIDEO_TCP_DEFAULT Qci type should be forwarded.",
                  GetVideoTcpDefaultBwp,
                  SetVideoTcpDefaultBwp)
    DECLARE_ATTR ("NGBR_MC_DELAY_SIGNAL",
                  "BWP index to which flows of NGBR_MC_DELAY_SIGNAL Qci type should be forwarded.",
                  GetMcDelaySignalBwp,
                  SetMcDelaySignalBwp)
    DECLARE_ATTR ("NGBR_MC_DATA",
                  "BWP index to which flows of NGBR_MC_DATA Qci type should be forwarded.",
                  GetMcDataBwp,
                  SetMcDataBwp)
    DECLARE_ATTR ("NGBR_V2X",
                  "BWP index to which flows of NGBR_V2X Qci type should be forwarded.",
                  GetNgbrV2xBwp,
                  SetNgbrV2xBwp)
    DECLARE_ATTR ("NGBR_LOW_LAT_EMBB",
                  "BWP index to which flows of NGBR_LOW_LAT_EMBB Qci type should be forwarded.",
                  GetLowLatEmbbBwp,
                  SetLowLatEmbbBwp)
    DECLARE_ATTR ("DGBR_DISCRETE_AUT_SMALL",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_SMALL Qci type should be forwarded.",
                  GetDiscreteAutSmallBwp,
                  SetDiscreteAutSmallBwp)
    DECLARE_ATTR ("DGBR_DISCRETE_AUT_LARGE",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_LARGE Qci type should be forwarded.",
                  GetDiscreteAutLargeBwp,
                  SetDiscreteAutLargeBwp)
    DECLARE_ATTR ("DGBR_ITS",
                  "BWP index to which flows of DGBR_ITS Qci type should be forwarded.",
                  GetItsBwp,
                  SetItsBwp)
    DECLARE_ATTR ("DGBR_ELECTRICITY",
                  "BWP index to which flows of DGBR_ELECTRICITY Qci type should be forwarded.",
                  GetElectricityBwp,
                  SetElectricityBwp)
    DECLARE_ATTR ("NGBR_NRT_METERING",
                  "BWP index to which flows of NGBR_NRT_METERING Qci type should be forwarded.",
                  GetMetering1Bwp,
                  SetMetering1Bwp)
    DECLARE_ATTR ("NGBR_NRT_METERING2",
                  "BWP index to which flows of NGBR_NRT_METERING2 Qci type should be forwarded.",
                  GetMetering2Bwp,
                  SetMetering2Bwp)
    DECLARE_ATTR ("NGBR_NRT_METERING3",
                  "BWP index to which flows of NGBR_NRT_METERING3 Qci type should be forwarded.",
                  GetMetering3Bwp,
                  SetMetering3Bwp)
    DECLARE_ATTR ("NGBR_NRT_METERING4",
                  "BWP index to which flows of NGBR_NRT_METERING4 Qci type should be forwarded.",
                  GetMetering4Bwp,
                  SetMetering4Bwp)

  ;
  return tid;
}

void
BwpManagerAlgorithmStatic::Init ()
{

}

void
BwpManagerAlgorithmStatic::Run ()
{

}

void
BwpManagerAlgorithmStatic::RandomSwitch ()
{

}

uint8_t
BwpManagerAlgorithmStatic::GetBwpForEpsBearer (const EpsBearer::Qci &v) const
{
  return m_qciToBwpMap.at (v);
}

NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithmRlCentral);

#define DECLARE_ATTR_RLCENTRAL(NAME,DESC,GETTER,SETTER)                              \
  .AddAttribute (NAME,                                                     \
                 DESC,                                                     \
                 UintegerValue (0),                                        \
                 MakeUintegerAccessor (&BwpManagerAlgorithmRlCentral::GETTER, \
                                       &BwpManagerAlgorithmRlCentral::SETTER),\
                 MakeUintegerChecker<uint8_t> (0, 9))

TypeId
BwpManagerAlgorithmRlCentral::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithmRlCentral")
    .SetParent<BwpManagerAlgorithm> ()
    .SetGroupName ("nr")
    .AddConstructor<BwpManagerAlgorithmRlCentral> ()
    DECLARE_ATTR_RLCENTRAL ("GBR_CONV_VOICE",
                  "BWP index to which flows of this Qci type should be forwarded.",
                  GetConvVoiceBwp,
                  SetConvVoiceBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_CONV_VIDEO",
                  "BWP index to which flows of GBR_CONV_VIDEO Qci type should be forwarded.",
                  GetConvVideoBwp,
                  SetConvVideoBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_GAMING",
                  "BWP index to which flows of GBR_GAMING Qci type should be forwarded.",
                  GetGamingBwp,
                  SetGamingBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_NON_CONV_VIDEO",
                  "BWP index to which flows of GBR_NON_CONV_VIDEO Qci type should be forwarded.",
                  GetNonConvVideoBwp,
                  SetNonConvVideoBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_MC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_MC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetMcPttBwp,
                  SetMcPttBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_NMC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_NMC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetNmcPttBwp,
                  SetNmcPttBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_MC_VIDEO",
                  "BWP index to which flows of GBR_MC_VIDEO Qci type should be forwarded.",
                  GetMcVideoBwp,
                  SetMcVideoBwp)
    DECLARE_ATTR_RLCENTRAL ("GBR_V2X",
                  "BWP index to which flows of GBR_V2X Qci type should be forwarded.",
                  GetGbrV2xBwp,
                  SetGbrV2xBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_IMS",
                  "BWP index to which flows of NGBR_IMS Qci type should be forwarded.",
                  GetImsBwp,
                  SetImsBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_VIDEO_TCP_OPERATOR",
                  "BWP index to which flows of NGBR_VIDEO_TCP_OPERATOR Qci type should be forwarded.",
                  GetVideoTcpOpBwp,
                  SetVideoTcpOpBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_VOICE_VIDEO_GAMING",
                  "BWP index to which flows of NGBR_VOICE_VIDEO_GAMING Qci type should be forwarded.",
                  GetVideoGamingBwp,
                  SetVideoGamingBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_VIDEO_TCP_PREMIUM",
                  "BWP index to which flows of NGBR_VIDEO_TCP_PREMIUM Qci type should be forwarded.",
                  GetVideoTcpPremiumBwp,
                  SetVideoTcpPremiumBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_VIDEO_TCP_DEFAULT",
                  "BWP index to which flows of NGBR_VIDEO_TCP_DEFAULT Qci type should be forwarded.",
                  GetVideoTcpDefaultBwp,
                  SetVideoTcpDefaultBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_MC_DELAY_SIGNAL",
                  "BWP index to which flows of NGBR_MC_DELAY_SIGNAL Qci type should be forwarded.",
                  GetMcDelaySignalBwp,
                  SetMcDelaySignalBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_MC_DATA",
                  "BWP index to which flows of NGBR_MC_DATA Qci type should be forwarded.",
                  GetMcDataBwp,
                  SetMcDataBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_V2X",
                  "BWP index to which flows of NGBR_V2X Qci type should be forwarded.",
                  GetNgbrV2xBwp,
                  SetNgbrV2xBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_LOW_LAT_EMBB",
                  "BWP index to which flows of NGBR_LOW_LAT_EMBB Qci type should be forwarded.",
                  GetLowLatEmbbBwp,
                  SetLowLatEmbbBwp)
    DECLARE_ATTR_RLCENTRAL ("DGBR_DISCRETE_AUT_SMALL",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_SMALL Qci type should be forwarded.",
                  GetDiscreteAutSmallBwp,
                  SetDiscreteAutSmallBwp)
    DECLARE_ATTR_RLCENTRAL ("DGBR_DISCRETE_AUT_LARGE",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_LARGE Qci type should be forwarded.",
                  GetDiscreteAutLargeBwp,
                  SetDiscreteAutLargeBwp)
    DECLARE_ATTR_RLCENTRAL ("DGBR_ITS",
                  "BWP index to which flows of DGBR_ITS Qci type should be forwarded.",
                  GetItsBwp,
                  SetItsBwp)
    DECLARE_ATTR_RLCENTRAL ("DGBR_ELECTRICITY",
                  "BWP index to which flows of DGBR_ELECTRICITY Qci type should be forwarded.",
                  GetElectricityBwp,
                  SetElectricityBwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_NRT_METERING",
                  "BWP index to which flows of NGBR_NRT_METERING Qci type should be forwarded.",
                  GetMetering1Bwp,
                  SetMetering1Bwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_NRT_METERING2",
                  "BWP index to which flows of NGBR_NRT_METERING2 Qci type should be forwarded.",
                  GetMetering2Bwp,
                  SetMetering2Bwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_NRT_METERING3",
                  "BWP index to which flows of NGBR_NRT_METERING3 Qci type should be forwarded.",
                  GetMetering3Bwp,
                  SetMetering3Bwp)
    DECLARE_ATTR_RLCENTRAL ("NGBR_NRT_METERING4",
                  "BWP index to which flows of NGBR_NRT_METERING4 Qci type should be forwarded.",
                  GetMetering4Bwp,
                  SetMetering4Bwp)
    .AddAttribute ("BwpIdSelected",
                    "ID of Selected BWP",
                    UintegerValue (0),
                    MakeUintegerAccessor (&BwpManagerAlgorithmRlCentral::SetBwpIdSelected,
                              &BwpManagerAlgorithmRlCentral::GetBwpIdSelected),
                    MakeUintegerChecker<uint32_t>())
    .AddAttribute ("SwitchBwpIds",
                  "String with BWP IDs used by MAB switch",
                  StringValue ("0|0|0|0|"),
                  MakeStringAccessor (&BwpManagerAlgorithmRlCentral::SetSwitchBwpIds,
                            &BwpManagerAlgorithmRlCentral::GetSwitchBwpIds),
                  MakeStringChecker())
  ;
  return tid;
}

void
BwpManagerAlgorithmRlCentral::Init ()
{

}

void
BwpManagerAlgorithmRlCentral::Run ()
{

}

void
BwpManagerAlgorithmRlCentral::RandomSwitch ()
{

}

std::string
BwpManagerAlgorithmRlCentral::GetSwitchBwpIds () const
{
  return m_SwitchBwpIds;
}

void
BwpManagerAlgorithmRlCentral::SetSwitchBwpIds (std::string SwitchBwpIds)
{
  NS_LOG_FUNCTION (this << SwitchBwpIds);
  m_SwitchBwpIds = SwitchBwpIds;
}

uint32_t
BwpManagerAlgorithmRlCentral::GetBwpIdSelected () const
{
  return m_BwpIdSelected;
}

void
BwpManagerAlgorithmRlCentral::SetBwpIdSelected (uint32_t BwpIdSelected)
{
  NS_LOG_FUNCTION (this << BwpIdSelected);
  m_BwpIdSelected = BwpIdSelected;
}

uint8_t
BwpManagerAlgorithmRlCentral::GetBwpForEpsBearer (const EpsBearer::Qci &v) const
{
  return m_BwpIdSelected;
}


NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithmMab);

#define DECLARE_ATTR_MAB(NAME,DESC,GETTER,SETTER)                              \
  .AddAttribute (NAME,                                                     \
                 DESC,                                                     \
                 UintegerValue (0),                                        \
                 MakeUintegerAccessor (&BwpManagerAlgorithmMab::GETTER, \
                                       &BwpManagerAlgorithmMab::SETTER),\
                 MakeUintegerChecker<uint8_t> (0, 9))

TypeId
BwpManagerAlgorithmMab::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithmMab")
    .SetParent<BwpManagerAlgorithm> ()
    .SetGroupName ("nr")
    .AddConstructor<BwpManagerAlgorithmMab> ()
    DECLARE_ATTR_MAB ("GBR_CONV_VOICE",
                  "BWP index to which flows of this Qci type should be forwarded.",
                  GetConvVoiceBwp,
                  SetConvVoiceBwp)
    DECLARE_ATTR_MAB ("GBR_CONV_VIDEO",
                  "BWP index to which flows of GBR_CONV_VIDEO Qci type should be forwarded.",
                  GetConvVideoBwp,
                  SetConvVideoBwp)
    DECLARE_ATTR_MAB ("GBR_GAMING",
                  "BWP index to which flows of GBR_GAMING Qci type should be forwarded.",
                  GetGamingBwp,
                  SetGamingBwp)
    DECLARE_ATTR_MAB ("GBR_NON_CONV_VIDEO",
                  "BWP index to which flows of GBR_NON_CONV_VIDEO Qci type should be forwarded.",
                  GetNonConvVideoBwp,
                  SetNonConvVideoBwp)
    DECLARE_ATTR_MAB ("GBR_MC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_MC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetMcPttBwp,
                  SetMcPttBwp)
    DECLARE_ATTR_MAB ("GBR_NMC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_NMC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetNmcPttBwp,
                  SetNmcPttBwp)
    DECLARE_ATTR_MAB ("GBR_MC_VIDEO",
                  "BWP index to which flows of GBR_MC_VIDEO Qci type should be forwarded.",
                  GetMcVideoBwp,
                  SetMcVideoBwp)
    DECLARE_ATTR_MAB ("GBR_V2X",
                  "BWP index to which flows of GBR_V2X Qci type should be forwarded.",
                  GetGbrV2xBwp,
                  SetGbrV2xBwp)
    DECLARE_ATTR_MAB ("NGBR_IMS",
                  "BWP index to which flows of NGBR_IMS Qci type should be forwarded.",
                  GetImsBwp,
                  SetImsBwp)
    DECLARE_ATTR_MAB ("NGBR_VIDEO_TCP_OPERATOR",
                  "BWP index to which flows of NGBR_VIDEO_TCP_OPERATOR Qci type should be forwarded.",
                  GetVideoTcpOpBwp,
                  SetVideoTcpOpBwp)
    DECLARE_ATTR_MAB ("NGBR_VOICE_VIDEO_GAMING",
                  "BWP index to which flows of NGBR_VOICE_VIDEO_GAMING Qci type should be forwarded.",
                  GetVideoGamingBwp,
                  SetVideoGamingBwp)
    DECLARE_ATTR_MAB ("NGBR_VIDEO_TCP_PREMIUM",
                  "BWP index to which flows of NGBR_VIDEO_TCP_PREMIUM Qci type should be forwarded.",
                  GetVideoTcpPremiumBwp,
                  SetVideoTcpPremiumBwp)
    DECLARE_ATTR_MAB ("NGBR_VIDEO_TCP_DEFAULT",
                  "BWP index to which flows of NGBR_VIDEO_TCP_DEFAULT Qci type should be forwarded.",
                  GetVideoTcpDefaultBwp,
                  SetVideoTcpDefaultBwp)
    DECLARE_ATTR_MAB ("NGBR_MC_DELAY_SIGNAL",
                  "BWP index to which flows of NGBR_MC_DELAY_SIGNAL Qci type should be forwarded.",
                  GetMcDelaySignalBwp,
                  SetMcDelaySignalBwp)
    DECLARE_ATTR_MAB ("NGBR_MC_DATA",
                  "BWP index to which flows of NGBR_MC_DATA Qci type should be forwarded.",
                  GetMcDataBwp,
                  SetMcDataBwp)
    DECLARE_ATTR_MAB ("NGBR_V2X",
                  "BWP index to which flows of NGBR_V2X Qci type should be forwarded.",
                  GetNgbrV2xBwp,
                  SetNgbrV2xBwp)
    DECLARE_ATTR_MAB ("NGBR_LOW_LAT_EMBB",
                  "BWP index to which flows of NGBR_LOW_LAT_EMBB Qci type should be forwarded.",
                  GetLowLatEmbbBwp,
                  SetLowLatEmbbBwp)
    DECLARE_ATTR_MAB ("DGBR_DISCRETE_AUT_SMALL",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_SMALL Qci type should be forwarded.",
                  GetDiscreteAutSmallBwp,
                  SetDiscreteAutSmallBwp)
    DECLARE_ATTR_MAB ("DGBR_DISCRETE_AUT_LARGE",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_LARGE Qci type should be forwarded.",
                  GetDiscreteAutLargeBwp,
                  SetDiscreteAutLargeBwp)
    DECLARE_ATTR_MAB ("DGBR_ITS",
                  "BWP index to which flows of DGBR_ITS Qci type should be forwarded.",
                  GetItsBwp,
                  SetItsBwp)
    DECLARE_ATTR_MAB ("DGBR_ELECTRICITY",
                  "BWP index to which flows of DGBR_ELECTRICITY Qci type should be forwarded.",
                  GetElectricityBwp,
                  SetElectricityBwp)
    DECLARE_ATTR_MAB ("NGBR_NRT_METERING",
                  "BWP index to which flows of NGBR_NRT_METERING Qci type should be forwarded.",
                  GetMetering1Bwp,
                  SetMetering1Bwp)
    DECLARE_ATTR_MAB ("NGBR_NRT_METERING2",
                  "BWP index to which flows of NGBR_NRT_METERING2 Qci type should be forwarded.",
                  GetMetering2Bwp,
                  SetMetering2Bwp)
    DECLARE_ATTR_MAB ("NGBR_NRT_METERING3",
                  "BWP index to which flows of NGBR_NRT_METERING3 Qci type should be forwarded.",
                  GetMetering3Bwp,
                  SetMetering3Bwp)
    DECLARE_ATTR_MAB ("NGBR_NRT_METERING4",
                  "BWP index to which flows of NGBR_NRT_METERING4 Qci type should be forwarded.",
                  GetMetering4Bwp,
                  SetMetering4Bwp)
   .AddAttribute ("MetricValue",
				 "Metric Value ",
				 DoubleValue (6),
				 MakeDoubleAccessor (&BwpManagerAlgorithmMab::SetMetricValue,
									   &BwpManagerAlgorithmMab::GetMetricValue),
			   MakeDoubleChecker<double>())
   .AddAttribute ("Epsilon",
				 "Epsilon",
				 DoubleValue (0.1),
				 MakeDoubleAccessor (&BwpManagerAlgorithmMab::SetEpsilonValue,
						 	 	 	 &BwpManagerAlgorithmMab::GetEpsilonValue),
				MakeDoubleChecker<double>())
	.AddAttribute ("Na",
				"# of actions",
				UintegerValue (1),
				MakeUintegerAccessor (&BwpManagerAlgorithmMab::SetNa,
									&BwpManagerAlgorithmMab::GetNa),
				MakeUintegerChecker<uint32_t>())
	.AddAttribute ("SwitchBwpIds",
					"String with BWP IDs used by MAB switch",
					StringValue ("0|0|0|0|"),
					MakeStringAccessor (&BwpManagerAlgorithmMab::SetSwitchBwpIds,
										&BwpManagerAlgorithmMab::GetSwitchBwpIds),
					MakeStringChecker())

  ;
  return tid;
}

double
BwpManagerAlgorithmMab::GetMetricValue () const
{
  return m_metricvalue;
}

void
BwpManagerAlgorithmMab::SetMetricValue (double MetricValue)
{
  NS_LOG_FUNCTION (this << MetricValue);
  m_metricvalue = MetricValue;
}

double
BwpManagerAlgorithmMab::GetEpsilonValue () const
{
  return m_epsilon;
}

void
BwpManagerAlgorithmMab::SetEpsilonValue (double Epsilon)
{
  NS_LOG_FUNCTION (this << Epsilon);
  m_epsilon = Epsilon;
}

uint32_t
BwpManagerAlgorithmMab::GetNa () const
{
  return m_Na;
}

void
BwpManagerAlgorithmMab::SetNa (uint32_t Na)
{
  NS_LOG_FUNCTION (this << Na);
  m_Na = Na;
}

std::string
BwpManagerAlgorithmMab::GetSwitchBwpIds () const
{
  return m_SwitchBwpIds;
}

void
BwpManagerAlgorithmMab::SetSwitchBwpIds (std::string SwitchBwpIds)
{
  NS_LOG_FUNCTION (this << SwitchBwpIds);
  m_SwitchBwpIds = SwitchBwpIds;
}

void
BwpManagerAlgorithmMab::split(std::string s, std::string del)
{
	//std::vector<int> myvector{};
	//myvector.push_back(6);
	int start = 0;
	int end = s.find(del);
	while (end != -1) {
		//std::cout << s.substr(start, end - start) << std::endl;
		//int num = std::stoi(s.substr(start, end - start));
		BwpIdList.push_back(std::stoi(s.substr(start, end - start)));
		start = end + del.size();
		end = s.find(del, start);
	}
	//std::cout << s.substr(start, end - start);
}


void
BwpManagerAlgorithmMab::Init ()
{
	size = m_Na;
	epsilon = m_epsilon;
	trackAction = (int) (0);
	//trackAction = (int) (DC*10 -1);
	//fileName = "/home/martins/eclipse-workspace/ns-3/Out";
	for (int i=0; i < size; i++){
		QMab.push_back(0);
		NMab.push_back(0);
		ActionsMab.push_back(0);
	}

}


void
BwpManagerAlgorithmMab::Run ()
{
	double aggRate = m_metricvalue;
	std::ofstream myfile;

	//new method
	NMab[trackAction] += 1;
	QMab[trackAction] = QMab[trackAction] + (aggRate - QMab[trackAction])/NMab[trackAction];

	double e = (double) std::rand()/RAND_MAX;
	int A;

	if (e < epsilon){

		A = std::rand()%size;
		epsilon /= 1.025;
	}
	else{

		std::vector<double>::iterator result;
		result = std::min_element(QMab.begin(),QMab.end());
		A=std::distance(QMab.begin(), result);
		//std::cout << "min element at: " << std::distance(QMab.begin(), result) << '\n';
	}

	std::string a = m_SwitchBwpIds;
	split(a, "|");
	BwpIdSelected = BwpIdList[A];

	//Next action e reset rates values
	trackAction = A;
	aggRate = 0;

}

void
BwpManagerAlgorithmMab::RandomSwitch ()
{
  std::string a = m_SwitchBwpIds;
  split(a, "|");
  int index = (rand() % m_Na);
  BwpIdSelected = BwpIdList[index];


}

uint8_t
BwpManagerAlgorithmMab::GetBwpForEpsBearer (const EpsBearer::Qci &v) const
{
  return BwpIdSelected;
}

NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithmMabv2);

#define DECLARE_ATTR_MABV2(NAME,DESC,GETTER,SETTER)                              \
  .AddAttribute (NAME,                                                     \
                 DESC,                                                     \
                 UintegerValue (0),                                        \
                 MakeUintegerAccessor (&BwpManagerAlgorithmMabv2::GETTER, \
                                       &BwpManagerAlgorithmMabv2::SETTER),\
                 MakeUintegerChecker<uint8_t> (0, 9))

TypeId
BwpManagerAlgorithmMabv2::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithmMabv2")
    .SetParent<BwpManagerAlgorithm> ()
    .SetGroupName ("nr")
    .AddConstructor<BwpManagerAlgorithmMabv2> ()
    DECLARE_ATTR_MABV2 ("GBR_CONV_VOICE",
                  "BWP index to which flows of this Qci type should be forwarded.",
                  GetConvVoiceBwp,
                  SetConvVoiceBwp)
    DECLARE_ATTR_MABV2 ("GBR_CONV_VIDEO",
                  "BWP index to which flows of GBR_CONV_VIDEO Qci type should be forwarded.",
                  GetConvVideoBwp,
                  SetConvVideoBwp)
    DECLARE_ATTR_MABV2 ("GBR_GAMING",
                  "BWP index to which flows of GBR_GAMING Qci type should be forwarded.",
                  GetGamingBwp,
                  SetGamingBwp)
    DECLARE_ATTR_MABV2 ("GBR_NON_CONV_VIDEO",
                  "BWP index to which flows of GBR_NON_CONV_VIDEO Qci type should be forwarded.",
                  GetNonConvVideoBwp,
                  SetNonConvVideoBwp)
    DECLARE_ATTR_MABV2 ("GBR_MC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_MC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetMcPttBwp,
                  SetMcPttBwp)
    DECLARE_ATTR_MABV2 ("GBR_NMC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_NMC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetNmcPttBwp,
                  SetNmcPttBwp)
    DECLARE_ATTR_MABV2 ("GBR_MC_VIDEO",
                  "BWP index to which flows of GBR_MC_VIDEO Qci type should be forwarded.",
                  GetMcVideoBwp,
                  SetMcVideoBwp)
    DECLARE_ATTR_MABV2 ("GBR_V2X",
                  "BWP index to which flows of GBR_V2X Qci type should be forwarded.",
                  GetGbrV2xBwp,
                  SetGbrV2xBwp)
    DECLARE_ATTR_MABV2 ("NGBR_IMS",
                  "BWP index to which flows of NGBR_IMS Qci type should be forwarded.",
                  GetImsBwp,
                  SetImsBwp)
    DECLARE_ATTR_MABV2 ("NGBR_VIDEO_TCP_OPERATOR",
                  "BWP index to which flows of NGBR_VIDEO_TCP_OPERATOR Qci type should be forwarded.",
                  GetVideoTcpOpBwp,
                  SetVideoTcpOpBwp)
    DECLARE_ATTR_MABV2 ("NGBR_VOICE_VIDEO_GAMING",
                  "BWP index to which flows of NGBR_VOICE_VIDEO_GAMING Qci type should be forwarded.",
                  GetVideoGamingBwp,
                  SetVideoGamingBwp)
    DECLARE_ATTR_MABV2 ("NGBR_VIDEO_TCP_PREMIUM",
                  "BWP index to which flows of NGBR_VIDEO_TCP_PREMIUM Qci type should be forwarded.",
                  GetVideoTcpPremiumBwp,
                  SetVideoTcpPremiumBwp)
    DECLARE_ATTR_MABV2 ("NGBR_VIDEO_TCP_DEFAULT",
                  "BWP index to which flows of NGBR_VIDEO_TCP_DEFAULT Qci type should be forwarded.",
                  GetVideoTcpDefaultBwp,
                  SetVideoTcpDefaultBwp)
    DECLARE_ATTR_MABV2 ("NGBR_MC_DELAY_SIGNAL",
                  "BWP index to which flows of NGBR_MC_DELAY_SIGNAL Qci type should be forwarded.",
                  GetMcDelaySignalBwp,
                  SetMcDelaySignalBwp)
    DECLARE_ATTR_MABV2 ("NGBR_MC_DATA",
                  "BWP index to which flows of NGBR_MC_DATA Qci type should be forwarded.",
                  GetMcDataBwp,
                  SetMcDataBwp)
    DECLARE_ATTR_MABV2 ("NGBR_V2X",
                  "BWP index to which flows of NGBR_V2X Qci type should be forwarded.",
                  GetNgbrV2xBwp,
                  SetNgbrV2xBwp)
    DECLARE_ATTR_MABV2 ("NGBR_LOW_LAT_EMBB",
                  "BWP index to which flows of NGBR_LOW_LAT_EMBB Qci type should be forwarded.",
                  GetLowLatEmbbBwp,
                  SetLowLatEmbbBwp)
    DECLARE_ATTR_MABV2 ("DGBR_DISCRETE_AUT_SMALL",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_SMALL Qci type should be forwarded.",
                  GetDiscreteAutSmallBwp,
                  SetDiscreteAutSmallBwp)
    DECLARE_ATTR_MABV2 ("DGBR_DISCRETE_AUT_LARGE",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_LARGE Qci type should be forwarded.",
                  GetDiscreteAutLargeBwp,
                  SetDiscreteAutLargeBwp)
    DECLARE_ATTR_MABV2 ("DGBR_ITS",
                  "BWP index to which flows of DGBR_ITS Qci type should be forwarded.",
                  GetItsBwp,
                  SetItsBwp)
    DECLARE_ATTR_MABV2 ("DGBR_ELECTRICITY",
                  "BWP index to which flows of DGBR_ELECTRICITY Qci type should be forwarded.",
                  GetElectricityBwp,
                  SetElectricityBwp)
    DECLARE_ATTR_MABV2 ("NGBR_NRT_METERING",
                  "BWP index to which flows of NGBR_NRT_METERING Qci type should be forwarded.",
                  GetMetering1Bwp,
                  SetMetering1Bwp)
    DECLARE_ATTR_MABV2 ("NGBR_NRT_METERING2",
                  "BWP index to which flows of NGBR_NRT_METERING2 Qci type should be forwarded.",
                  GetMetering2Bwp,
                  SetMetering2Bwp)
    DECLARE_ATTR_MABV2 ("NGBR_NRT_METERING3",
                  "BWP index to which flows of NGBR_NRT_METERING3 Qci type should be forwarded.",
                  GetMetering3Bwp,
                  SetMetering3Bwp)
    DECLARE_ATTR_MABV2 ("NGBR_NRT_METERING4",
                  "BWP index to which flows of NGBR_NRT_METERING4 Qci type should be forwarded.",
                  GetMetering4Bwp,
                  SetMetering4Bwp)
   .AddAttribute ("MetricValue",
				 "Metric Value ",
				 DoubleValue (6),
				 MakeDoubleAccessor (&BwpManagerAlgorithmMabv2::SetMetricValue,
									   &BwpManagerAlgorithmMabv2::GetMetricValue),
			   MakeDoubleChecker<double>())
   .AddAttribute ("Epsilon",
				 "Epsilon",
				 DoubleValue (0.1),
				 MakeDoubleAccessor (&BwpManagerAlgorithmMabv2::SetEpsilonValue,
						 	 	 	 &BwpManagerAlgorithmMabv2::GetEpsilonValue),
				MakeDoubleChecker<double>())
	.AddAttribute ("Na",
				"# of actions",
				UintegerValue (1),
				MakeUintegerAccessor (&BwpManagerAlgorithmMabv2::SetNa,
									&BwpManagerAlgorithmMabv2::GetNa),
				MakeUintegerChecker<uint32_t>())
	.AddAttribute ("SwitchBwpIds",
					"String with BWP IDs used by MAB switch",
					StringValue ("0|0|0|0|"),
					MakeStringAccessor (&BwpManagerAlgorithmMabv2::SetSwitchBwpIds,
										&BwpManagerAlgorithmMabv2::GetSwitchBwpIds),
					MakeStringChecker())
  .AddAttribute ("ChosenAction",
					"Chosen Action from Run()",
					UintegerValue (0),
					MakeUintegerAccessor (&BwpManagerAlgorithmMabv2::SetChosenAction,
								              	&BwpManagerAlgorithmMabv2::GetChosenAction),
				  MakeUintegerChecker<uint32_t>())
  .AddAttribute ("BwpIdSelected",
          "ID of Selected BWP",
          UintegerValue (0),
          MakeUintegerAccessor (&BwpManagerAlgorithmMabv2::SetBwpIdSelected,
                    &BwpManagerAlgorithmMabv2::GetBwpIdSelected),
          MakeUintegerChecker<uint32_t>())
;
  return tid;
}

double
BwpManagerAlgorithmMabv2::GetMetricValue () const
{
  return m_metricvalue;
}

void
BwpManagerAlgorithmMabv2::SetMetricValue (double MetricValue)
{
  NS_LOG_FUNCTION (this << MetricValue);
  m_metricvalue = MetricValue;
}

double
BwpManagerAlgorithmMabv2::GetEpsilonValue () const
{
  return m_epsilon;
}

void
BwpManagerAlgorithmMabv2::SetEpsilonValue (double Epsilon)
{
  NS_LOG_FUNCTION (this << Epsilon);
  m_epsilon = Epsilon;
}

uint32_t
BwpManagerAlgorithmMabv2::GetNa () const
{
  return m_Na;
}

void
BwpManagerAlgorithmMabv2::SetNa (uint32_t Na)
{
  NS_LOG_FUNCTION (this << Na);
  m_Na = Na;
}

std::string
BwpManagerAlgorithmMabv2::GetSwitchBwpIds () const
{
  return m_SwitchBwpIds;
}

void
BwpManagerAlgorithmMabv2::SetSwitchBwpIds (std::string SwitchBwpIds)
{
  NS_LOG_FUNCTION (this << SwitchBwpIds);
  m_SwitchBwpIds = SwitchBwpIds;
}

uint32_t
BwpManagerAlgorithmMabv2::GetChosenAction () const
{
  return trackAction;
}

void
BwpManagerAlgorithmMabv2::SetChosenAction (uint32_t Action)
{
  NS_LOG_FUNCTION (this << Action);
  trackAction = Action;
}

uint32_t
BwpManagerAlgorithmMabv2::GetBwpIdSelected () const
{
  return m_BwpIdSelected;
}

void
BwpManagerAlgorithmMabv2::SetBwpIdSelected (uint32_t BwpIdSelected)
{
  NS_LOG_FUNCTION (this << BwpIdSelected);
  m_BwpIdSelected = BwpIdSelected;
}

void
BwpManagerAlgorithmMabv2::split(std::string s, std::string del)
{
	//std::vector<int> myvector{};
	//myvector.push_back(6);
	int start = 0;
	int end = s.find(del);
	while (end != -1) {
		//std::cout << s.substr(start, end - start) << std::endl;
		//int num = std::stoi(s.substr(start, end - start));
		BwpIdList.push_back(std::stoi(s.substr(start, end - start)));
		start = end + del.size();
		end = s.find(del, start);
	}
	//std::cout << s.substr(start, end - start);
}


void
BwpManagerAlgorithmMabv2::Init ()
{
	size = m_Na;
	epsilon = m_epsilon;
	trackAction = (int) (0);
	//trackAction = (int) (DC*10 -1);
	//fileName = "/home/martins/eclipse-workspace/ns-3/Out";
	for (int i=0; i < size; i++){
		QMab.push_back(0);
		NMab.push_back(0);
		ActionsMab.push_back(0);
	}

}


void
BwpManagerAlgorithmMabv2::Run ()
{
	double aggRate = m_metricvalue;
	std::ofstream myfile;

	//new method
	NMab[trackAction] += 1;
	QMab[trackAction] = QMab[trackAction] + (aggRate - QMab[trackAction])/NMab[trackAction];

	double e = (double) std::rand()/RAND_MAX;
	uint32_t A;

	if (e < epsilon){

		A = std::rand()%size;
		epsilon /= 1.025;
	}
	else{

		std::vector<double>::iterator result;
		result = std::min_element(QMab.begin(),QMab.end());
		A=std::distance(QMab.begin(), result);
		//std::cout << "min element at: " << std::distance(QMab.begin(), result) << '\n';
	}

	//std::string a = m_SwitchBwpIds;
  //  return A;

	//split(a, "|");
	//BwpIdSelected = BwpIdList[A];

	//Next action e reset rates values
	trackAction = A;
	//aggRate = 0;

}

void
BwpManagerAlgorithmMabv2::RandomSwitch ()
{
  std::string a = m_SwitchBwpIds;
  split(a, "|");
  int index = (rand() % m_Na);
  BwpIdSelected = BwpIdList[index];


}

uint8_t
BwpManagerAlgorithmMabv2::GetBwpForEpsBearer (const EpsBearer::Qci &v) const
{
  return m_BwpIdSelected;
}


NS_OBJECT_ENSURE_REGISTERED (BwpManagerAlgorithmQL);

#define DECLARE_ATTR_QL(NAME,DESC,GETTER,SETTER)                              \
  .AddAttribute (NAME,                                                     \
                 DESC,                                                     \
                 UintegerValue (0),                                        \
                 MakeUintegerAccessor (&BwpManagerAlgorithmQL::GETTER, \
                                       &BwpManagerAlgorithmQL::SETTER),\
                 MakeUintegerChecker<uint8_t> (0, 9))

TypeId
BwpManagerAlgorithmQL::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::BwpManagerAlgorithmQL")
    .SetParent<BwpManagerAlgorithm> ()
    .SetGroupName ("nr")
    .AddConstructor<BwpManagerAlgorithmQL> ()
    DECLARE_ATTR_QL ("GBR_CONV_VOICE",
                  "BWP index to which flows of this Qci type should be forwarded.",
                  GetConvVoiceBwp,
                  SetConvVoiceBwp)
    DECLARE_ATTR_QL ("GBR_CONV_VIDEO",
                  "BWP index to which flows of GBR_CONV_VIDEO Qci type should be forwarded.",
                  GetConvVideoBwp,
                  SetConvVideoBwp)
    DECLARE_ATTR_QL ("GBR_GAMING",
                  "BWP index to which flows of GBR_GAMING Qci type should be forwarded.",
                  GetGamingBwp,
                  SetGamingBwp)
    DECLARE_ATTR_QL ("GBR_NON_CONV_VIDEO",
                  "BWP index to which flows of GBR_NON_CONV_VIDEO Qci type should be forwarded.",
                  GetNonConvVideoBwp,
                  SetNonConvVideoBwp)
    DECLARE_ATTR_QL ("GBR_MC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_MC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetMcPttBwp,
                  SetMcPttBwp)
    DECLARE_ATTR_QL ("GBR_NMC_PUSH_TO_TALK",
                  "BWP index to which flows of GBR_NMC_PUSH_TO_TALK Qci type should be forwarded.",
                  GetNmcPttBwp,
                  SetNmcPttBwp)
    DECLARE_ATTR_QL ("GBR_MC_VIDEO",
                  "BWP index to which flows of GBR_MC_VIDEO Qci type should be forwarded.",
                  GetMcVideoBwp,
                  SetMcVideoBwp)
    DECLARE_ATTR_QL ("GBR_V2X",
                  "BWP index to which flows of GBR_V2X Qci type should be forwarded.",
                  GetGbrV2xBwp,
                  SetGbrV2xBwp)
    DECLARE_ATTR_QL ("NGBR_IMS",
                  "BWP index to which flows of NGBR_IMS Qci type should be forwarded.",
                  GetImsBwp,
                  SetImsBwp)
    DECLARE_ATTR_QL ("NGBR_VIDEO_TCP_OPERATOR",
                  "BWP index to which flows of NGBR_VIDEO_TCP_OPERATOR Qci type should be forwarded.",
                  GetVideoTcpOpBwp,
                  SetVideoTcpOpBwp)
    DECLARE_ATTR_QL ("NGBR_VOICE_VIDEO_GAMING",
                  "BWP index to which flows of NGBR_VOICE_VIDEO_GAMING Qci type should be forwarded.",
                  GetVideoGamingBwp,
                  SetVideoGamingBwp)
    DECLARE_ATTR_QL ("NGBR_VIDEO_TCP_PREMIUM",
                  "BWP index to which flows of NGBR_VIDEO_TCP_PREMIUM Qci type should be forwarded.",
                  GetVideoTcpPremiumBwp,
                  SetVideoTcpPremiumBwp)
    DECLARE_ATTR_QL ("NGBR_VIDEO_TCP_DEFAULT",
                  "BWP index to which flows of NGBR_VIDEO_TCP_DEFAULT Qci type should be forwarded.",
                  GetVideoTcpDefaultBwp,
                  SetVideoTcpDefaultBwp)
    DECLARE_ATTR_QL ("NGBR_MC_DELAY_SIGNAL",
                  "BWP index to which flows of NGBR_MC_DELAY_SIGNAL Qci type should be forwarded.",
                  GetMcDelaySignalBwp,
                  SetMcDelaySignalBwp)
    DECLARE_ATTR_QL ("NGBR_MC_DATA",
                  "BWP index to which flows of NGBR_MC_DATA Qci type should be forwarded.",
                  GetMcDataBwp,
                  SetMcDataBwp)
    DECLARE_ATTR_QL ("NGBR_V2X",
                  "BWP index to which flows of NGBR_V2X Qci type should be forwarded.",
                  GetNgbrV2xBwp,
                  SetNgbrV2xBwp)
    DECLARE_ATTR_QL ("NGBR_LOW_LAT_EMBB",
                  "BWP index to which flows of NGBR_LOW_LAT_EMBB Qci type should be forwarded.",
                  GetLowLatEmbbBwp,
                  SetLowLatEmbbBwp)
    DECLARE_ATTR_QL ("DGBR_DISCRETE_AUT_SMALL",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_SMALL Qci type should be forwarded.",
                  GetDiscreteAutSmallBwp,
                  SetDiscreteAutSmallBwp)
    DECLARE_ATTR_QL ("DGBR_DISCRETE_AUT_LARGE",
                  "BWP index to which flows of DGBR_DISCRETE_AUT_LARGE Qci type should be forwarded.",
                  GetDiscreteAutLargeBwp,
                  SetDiscreteAutLargeBwp)
    DECLARE_ATTR_QL ("DGBR_ITS",
                  "BWP index to which flows of DGBR_ITS Qci type should be forwarded.",
                  GetItsBwp,
                  SetItsBwp)
    DECLARE_ATTR_QL ("DGBR_ELECTRICITY",
                  "BWP index to which flows of DGBR_ELECTRICITY Qci type should be forwarded.",
                  GetElectricityBwp,
                  SetElectricityBwp)
    DECLARE_ATTR_QL ("NGBR_NRT_METERING",
                  "BWP index to which flows of NGBR_NRT_METERING Qci type should be forwarded.",
                  GetMetering1Bwp,
                  SetMetering1Bwp)
    DECLARE_ATTR_QL ("NGBR_NRT_METERING2",
                  "BWP index to which flows of NGBR_NRT_METERING2 Qci type should be forwarded.",
                  GetMetering2Bwp,
                  SetMetering2Bwp)
    DECLARE_ATTR_QL ("NGBR_NRT_METERING3",
                  "BWP index to which flows of NGBR_NRT_METERING3 Qci type should be forwarded.",
                  GetMetering3Bwp,
                  SetMetering3Bwp)
    DECLARE_ATTR_QL ("NGBR_NRT_METERING4",
                  "BWP index to which flows of NGBR_NRT_METERING4 Qci type should be forwarded.",
                  GetMetering4Bwp,
                  SetMetering4Bwp)
   .AddAttribute ("MetricValue",
				 "Metric Value ",
				 DoubleValue (6),
				 MakeDoubleAccessor (&BwpManagerAlgorithmQL::SetMetricValue,
									   &BwpManagerAlgorithmQL::GetMetricValue),
			   MakeDoubleChecker<double>())
   .AddAttribute ("Epsilon",
				 "Epsilon",
				 DoubleValue (0.1),
				 MakeDoubleAccessor (&BwpManagerAlgorithmQL::SetEpsilonValue,
						 	 	 	 &BwpManagerAlgorithmQL::GetEpsilonValue),
				MakeDoubleChecker<double>())
    .AddAttribute ("Gama",
				 "Gama",
				 DoubleValue (0.9),
				 MakeDoubleAccessor (&BwpManagerAlgorithmQL::SetGamaValue,
						 	 	 	 &BwpManagerAlgorithmQL::GetGamaValue),
				MakeDoubleChecker<double>())
    .AddAttribute ("Alpha",
				 "Alpha",
				 DoubleValue (0.4),
				 MakeDoubleAccessor (&BwpManagerAlgorithmQL::SetAlphaValue,
						 	 	 	 &BwpManagerAlgorithmQL::GetAlphaValue),
				MakeDoubleChecker<double>())
	.AddAttribute ("Na",
				"# of actions",
				UintegerValue (1),
				MakeUintegerAccessor (&BwpManagerAlgorithmQL::SetNa,
									&BwpManagerAlgorithmQL::GetNa),
				MakeUintegerChecker<uint32_t>())
	.AddAttribute ("NStates",
				"# of States",
				UintegerValue (6),
				MakeUintegerAccessor (&BwpManagerAlgorithmQL::SetNStates,
									  &BwpManagerAlgorithmQL::GetNStates),
				MakeUintegerChecker<uint32_t> ())
	.AddAttribute ("State-Action",
					"# of States",
					StringValue ("0|300|1|600|2|900|3|1200|4|1500|5|1800|"),
					MakeStringAccessor (&BwpManagerAlgorithmQL::SetStateAction,
										  &BwpManagerAlgorithmQL::GetStateAction),
				    MakeStringChecker())
	.AddAttribute ("SwitchBwpIds",
					"String with BWP IDs used by MAB switch",
					StringValue ("0|0|0|0|"),
					MakeStringAccessor (&BwpManagerAlgorithmQL::SetSwitchBwpIds,
										&BwpManagerAlgorithmQL::GetSwitchBwpIds),
					MakeStringChecker())

  ;
  return tid;
}

double
BwpManagerAlgorithmQL::GetMetricValue () const
{
  return m_metricvalue;
}

void
BwpManagerAlgorithmQL::SetMetricValue (double MetricValue)
{
  NS_LOG_FUNCTION (this << MetricValue);
  m_metricvalue = MetricValue;
}

double
BwpManagerAlgorithmQL::GetEpsilonValue () const
{
  return m_epsilon;
}

void
BwpManagerAlgorithmQL::SetEpsilonValue (double Epsilon)
{
  NS_LOG_FUNCTION (this << Epsilon);
  m_epsilon = Epsilon;
}

double
BwpManagerAlgorithmQL::GetGamaValue () const
{
  return m_gama;
}

void
BwpManagerAlgorithmQL::SetGamaValue (double Gama)
{
  NS_LOG_FUNCTION (this << Gama);
  m_gama = Gama;
}

double
BwpManagerAlgorithmQL::GetAlphaValue () const
{
  return m_gama;
}

void
BwpManagerAlgorithmQL::SetAlphaValue (double Alpha)
{
  NS_LOG_FUNCTION (this << Alpha);
  m_alpha = Alpha;
}


uint32_t
BwpManagerAlgorithmQL::GetNa () const
{
  return m_Na;
}

void
BwpManagerAlgorithmQL::SetNa (uint32_t Na)
{
  NS_LOG_FUNCTION (this << Na);
  m_Na = Na;
}

uint32_t
BwpManagerAlgorithmQL::GetNStates () const
{
  return m_NStates;
}

void
BwpManagerAlgorithmQL::SetNStates (uint32_t NStates)
{
  NS_LOG_FUNCTION (this << NStates);
  m_NStates = NStates;
}

std::string
BwpManagerAlgorithmQL::GetStateAction () const
{
  return m_SwitchBwpIds;
}

void
BwpManagerAlgorithmQL::SetStateAction (std::string StateAction)
{
  NS_LOG_FUNCTION (this << StateAction);
  m_StateAction = StateAction;
}

std::string
BwpManagerAlgorithmQL::GetSwitchBwpIds () const
{
  return m_SwitchBwpIds;
}

void
BwpManagerAlgorithmQL::SetSwitchBwpIds (std::string SwitchBwpIds)
{
  NS_LOG_FUNCTION (this << SwitchBwpIds);
  m_SwitchBwpIds = SwitchBwpIds;
}

std::vector<double>
BwpManagerAlgorithmQL::split(std::string s, std::string del)
{
	std::vector<double> myvector{};
	//myvector.push_back(6);
	int start = 0;
	int end = s.find(del);
	while (end != -1) {
		//std::cout << s.substr(start, end - start) << std::endl;
		//int num = std::stoi(s.substr(start, end - start));
		myvector.push_back(std::stod(s.substr(start, end - start)));
		start = end + del.size();
		end = s.find(del, start);
	}
	//std::cout << s.substr(start, end - start);
	return myvector;
}

int 
BwpManagerAlgorithmQL::VerifyState (double MetricValue){
	std::string a = m_StateAction;
	std::vector<double> c = split(a, "|");

	int state;
	for (uint32_t iStates = 0; iStates < m_NStates; iStates++)
	{
		if (MetricValue <= c.at(2*iStates+1))
		{
			state=c.at(2*iStates);
			return state;
		}

	}

	return 0;


	/*if (avgSinr <= 300){ state = 0; }
	else if ( avgSinr > 300  && avgSinr <= 600 ) { state = 1; }
	else if ( avgSinr > 600 && avgSinr <= 900 ) { state = 2; }
	else if ( avgSinr > 900 && avgSinr <= 1200 ) { state = 3; }
	else if ( avgSinr > 1200 && avgSinr <= 1500 ) { state = 4; }
	else { state = 5; }

	return state;
	*/
}

void
BwpManagerAlgorithmQL::UpdateQMatrix(){

	int s = current_state;
	int last_s = old_state;
	int a = current_action;

	//double min_Q = GetAction (s, 'v', 0);
	double min_Q = GetMinAction (s, 'v');
	//double max_Q = GetAction (s, 'v', 1);

	double r = cost;

	QQL[last_s][a] = (1-m_alpha)*QQL[last_s][a] + m_alpha * ( r + (m_gama * min_Q));

	//m[last_s][a] = (1-alpha)*m[last_s][a] + alpha * ( r + (gama * min_Q));
}
double
BwpManagerAlgorithmQL::GetMinAction (int state, char option){
	int i_min = 0;
	for (uint32_t i=0;i<m_Na;i++){
		if (QQL[state][i] < QQL[state][i_min]){
			i_min = i;
		}
	}
	if (option == 'a') {return i_min;}
	else if (option == 'v') {
		//std::cout << "i_min: " << i_min << std::endl;
		//std::cout << "Value_min: " << m[state][i_min] << std::endl;
		return QQL[state][i_min];
	}
	else { std::cout << "Erro: No action found from GetMinAction!!" << std::endl; exit(1); }
}

int
BwpManagerAlgorithmQL::ChooseAction(){

    double e = (double) std::rand()/RAND_MAX;

    if (e < m_epsilon){
    	//return RandomIntUniform(0,n_actions-1);
    	return std::rand()%size;
    }
    else{
    	//return GetAction(current_state, 'a', 0);
    	return GetMinAction(current_state, 'a');
    	//return GetAction(current_state, 'a', 1);
    }
}

void
BwpManagerAlgorithmQL::Init ()
{
	size = m_Na;
	epsilon = m_epsilon;
	NStates = m_NStates;
  trackAction = (int) (0);
  
  current_state = 0;
  current_action = 0;
  old_state = 0;
  cost = 0;

  for(uint32_t i = 0; i<NStates; i++)
  {
      std::vector<double> myvector;
      for(int j = 0; j<size; j++)
      {
          myvector.push_back(0);
      }
      QQL.push_back(myvector);
      //NQL.push_back(myvector);
      //ActionsQL.push_back(myvector);
      //matrix.push_back(myvector);
  }

}


void
BwpManagerAlgorithmQL::Run ()
{
	double MetricValue = m_metricvalue;
	std::ofstream myfile;

	old_state = current_state; // Save the old state.

	current_state = VerifyState (MetricValue); // New state.

	cost = std::abs(1 - MetricValue);

	UpdateQMatrix();

	current_action = ChooseAction();

	std::string a = m_SwitchBwpIds;
	BwpIdList = split(a, "|");
	BwpIdSelected = BwpIdList[current_action];


	/*
	//new method
	NMab[trackAction] += 1;
	QMab[trackAction] = QMab[trackAction] + (aggRate - QMab[trackAction])/NMab[trackAction];

	double e = (double) std::rand()/RAND_MAX;
	int A;

	if (e < epsilon){

		A = std::rand()%size;
		epsilon /= 1.025;
	}
	else{

		std::vector<double>::iterator result;
		result = std::min_element(QMab.begin(),QMab.end());
		A=std::distance(QMab.begin(), result);
		//std::cout << "min element at: " << std::distance(QMab.begin(), result) << '\n';
	}

	std::string a = m_SwitchBwpIds;
	split(a, "|");
	BwpIdSelected = BwpIdList[A];

	//Next action e reset rates values
	trackAction = A;
	aggRate = 0;
	*/

}

void
BwpManagerAlgorithmQL::RandomSwitch ()
{
  std::string a = m_SwitchBwpIds;
  BwpIdList = split(a, "|");
  int index = (rand() % m_Na);
  BwpIdSelected = BwpIdList[index];

}

uint8_t
BwpManagerAlgorithmQL::GetBwpForEpsBearer (const EpsBearer::Qci &v) const
{
  return BwpIdSelected;
}


} // namespace ns3
