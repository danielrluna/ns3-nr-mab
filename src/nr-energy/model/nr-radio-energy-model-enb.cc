/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2020 IITKGP, INTEL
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
 * Author: Argha Sen <arghasen10@gmail.com>
 * Author: Jay Jayatheerthan <jay.jayatheerthan@intel.com>
 * Author: Sandip Chakraborty <sandipchkraborty@gmail.com>
 */
#include "ns3/simulator.h"
#include "ns3/trace-source-accessor.h"
#include "ns3/energy-source.h"
#include "nr-radio-energy-model-enb.h"
#include "ns3/log.h"
#include "ns3/config-store-module.h"
#include "ns3/config.h"

namespace ns3 {
NS_LOG_COMPONENT_DEFINE ("NrRadioEnergyModelEnb");
NS_OBJECT_ENSURE_REGISTERED (NrRadioEnergyModelEnb);

TypeId
NrRadioEnergyModelEnb::GetTypeId (void)
{
    static TypeId tid = TypeId ("ns3::NrRadioEnergyModelEnb")
        .SetParent<DeviceEnergyModel> ()
        .AddConstructor<NrRadioEnergyModelEnb> ()
        .AddTraceSource ("TotalEnergyConsumption",
                        "Total energy consumption of the radio device.",
                        MakeTraceSourceAccessor (&NrRadioEnergyModelEnb::m_totalEnergyConsumption),
                        "ns3::TracedValueCallback::Double")
        .AddTraceSource ("TotalEnergyConsumptionTrace",
                        "Total energy consumption of the radio device.",
                        MakeTraceSourceAccessor (&NrRadioEnergyModelEnb::m_totalEnergyConsumptionTrace),
                        "ns3::NrRadioEnergyModelEnb::SentTracedCallback")
        .AddAttribute ("DeepSleepA",
                        "The default Deep Sleep Current in Amperes.",
                        DoubleValue (86.3),
                        MakeDoubleAccessor (&NrRadioEnergyModelEnb::SetDeepSleepA,
                                            &NrRadioEnergyModelEnb::GetDeepSleepA),
                        MakeDoubleChecker<double> ())
        .AddAttribute ("RxCurrentA",
                        "The default Rx current in Amperes",
                        DoubleValue (138.9),
                        MakeDoubleAccessor (&NrRadioEnergyModelEnb::SetRxCurrentA,
                                            &NrRadioEnergyModelEnb::GetRxCurrentA),
                        MakeDoubleChecker<double> ())
        .AddAttribute ("TxCurrentA",
                        "The default Tx current in Amperes",
                        DoubleValue(742.2),
                        MakeDoubleAccessor (&NrRadioEnergyModelEnb::SetTxCurrentA,
                                            &NrRadioEnergyModelEnb::GetTxCurrentA),
                        MakeDoubleChecker<double> ())
  ;
  return tid;
}

NrRadioEnergyModelEnb::NrRadioEnergyModelEnb ()
:
 m_lastUpdateTime (Seconds(0.0))
{
    NS_LOG_FUNCTION (this);
    m_energyDepletionCallback.Nullify ();
    m_source = 0;
    m_currentState = 0;
    m_lastUpdateTime = Seconds (0);
}

NrRadioEnergyModelEnb::~NrRadioEnergyModelEnb ()
{
    NS_LOG_FUNCTION (this);
}

void
NrRadioEnergyModelEnb::SetEnergySource (Ptr<EnergySource> source)
{
    NS_LOG_FUNCTION (this << source);
    NS_ASSERT (source != NULL);
    m_source = source;
}

void
NrRadioEnergyModelEnb::SetNode (Ptr<Node> node)
{
  NS_LOG_FUNCTION (this << node);
  NS_ASSERT (node != NULL);
  m_node = node;
}

Ptr<Node>
NrRadioEnergyModelEnb::GetNode () const
{
  NS_LOG_FUNCTION (this);
  return m_node;
}

double
NrRadioEnergyModelEnb::GetTotalEnergyConsumption (void) const
{
  NS_LOG_FUNCTION (this);
  Time duration = Simulator::Now () - m_lastUpdateTime;
  NS_ASSERT (duration.IsPositive ());
  double energyToDecrease = 0.0;
  double supplyVoltage = m_source->GetSupplyVoltage ();
  energyToDecrease = duration.GetSeconds () * GetStateA(m_currentState) * supplyVoltage;

  m_source->UpdateEnergySource ();
  
  return m_totalEnergyConsumption + energyToDecrease;
}

double 
NrRadioEnergyModelEnb::GetDeepSleepA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_deepSleepCurrentA;
}

void
NrRadioEnergyModelEnb::SetDeepSleepA (double deepSleepA)
{
  NS_LOG_FUNCTION (this << deepSleepA);
  m_deepSleepCurrentA = deepSleepA;
}


double 
NrRadioEnergyModelEnb::GetRxCurrentA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_rxCurrentA;
}

void 
NrRadioEnergyModelEnb::SetRxCurrentA (double rxCurrentA)
{
  NS_LOG_FUNCTION (this << rxCurrentA);
  m_rxCurrentA = rxCurrentA;
} 

double 
NrRadioEnergyModelEnb::GetTxCurrentA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_txCurrentA;
}

void 
NrRadioEnergyModelEnb::SetTxCurrentA (double txCurrentA)
{
  NS_LOG_FUNCTION (this << txCurrentA);
  m_txCurrentA = txCurrentA;
}

void
NrRadioEnergyModelEnb::SetEnergyDepletionCallback (
  NrRadioEnergyDepletionCallback callback
)
{
  NS_LOG_FUNCTION (this);
  if (callback.IsNull ())
  {
    NS_LOG_DEBUG ("NrRadioEnergyModelEnb:Setting NULL energy depletion callback!");
  }
  m_energyDepletionCallback = callback;
}

void
NrRadioEnergyModelEnb::SetEnergyRechargedCallback (
  NrRadioEnergyRechargedCallback callback
)
{
  NS_LOG_FUNCTION (this);
  if (callback.IsNull ())
  {
    NS_LOG_DEBUG ("NrRadioEnergyModelEnb:Setting NULL energy recharged callback!");
  }
  m_energyRechargedCallback = callback;
}

void 
NrRadioEnergyModelEnb::ChangeStateEvent(int32_t oldState, int32_t newState,int32_t BwpIndex)
{
  //ChangeState (newState);
  ChangeStateWithBwp (newState,BwpIndex);
}

void 
NrRadioEnergyModelEnb::ChangeStateWithBwp (int state, int32_t BwpIndex)
{
  NS_LOG_FUNCTION (this << state);


  Time duration = Simulator::Now () - m_lastUpdateTime;
  NS_ASSERT (duration.IsPositive ());

  double supplyVoltage = m_source->GetSupplyVoltage ();
  double energyToDecrease = duration.GetSeconds () * GetStateA (m_currentState) * supplyVoltage;

  m_totalEnergyConsumption += energyToDecrease;
  m_totalEnergyConsumptionTrace (energyToDecrease, m_totalEnergyConsumption,m_currentState,BwpIndex);
  NS_ASSERT (m_totalEnergyConsumption <= m_source->GetInitialEnergy ());

  m_lastUpdateTime = Simulator::Now ();
  m_source->UpdateEnergySource ();
  m_currentState = state;
  m_previousState = m_currentState;


}

void 
NrRadioEnergyModelEnb::ChangeState (int state)
{
  NS_LOG_FUNCTION (this << state);


  Time duration = Simulator::Now () - m_lastUpdateTime;
  NS_ASSERT (duration.IsPositive ());

  double supplyVoltage = m_source->GetSupplyVoltage ();
  double energyToDecrease = duration.GetSeconds () * GetStateA (m_currentState) * supplyVoltage;

  m_totalEnergyConsumption += energyToDecrease;
  //m_totalEnergyConsumptionTrace (energyToDecrease, m_totalEnergyConsumption,state);
  NS_ASSERT (m_totalEnergyConsumption <= m_source->GetInitialEnergy ());

  m_lastUpdateTime = Simulator::Now ();
  m_source->UpdateEnergySource ();
  m_currentState = state;
  m_previousState = m_currentState;


}

void 
NrRadioEnergyModelEnb::HandleEnergyDepletion (void)
{
  NS_LOG_FUNCTION (this);
  NS_LOG_DEBUG ("NrRadioEnergyModelEnb:Energy is depleted!");
  // invoke energy depletion callback, if set.
  if (!m_energyDepletionCallback.IsNull ())
    {
      m_energyDepletionCallback ();
    }
}

void
NrRadioEnergyModelEnb::HandleEnergyRecharged (void)
{
  NS_LOG_FUNCTION (this);
  NS_LOG_DEBUG ("NrRadioEnergyModelEnb:Energy is recharged!");
  // invoke energy recharged callback, if set.
  if (!m_energyRechargedCallback.IsNull ())
    {
      m_energyRechargedCallback ();
    }
}


/* 
* Private functions start here
*/

void 
NrRadioEnergyModelEnb::DoDispose (void)
{
  NS_LOG_FUNCTION (this);
  m_source = NULL;
  m_energyDepletionCallback.Nullify ();
}

double
NrRadioEnergyModelEnb::GetStateA (int state) const
{
  switch (state)
  {
  case 0:
    return m_deepSleepCurrentA;
  case 1:
    return m_txCurrentA;
  case 2:
    return m_rxCurrentA;
  case 3:
    return m_rxCurrentA;
  case 4:
    return m_rxCurrentA;
  case 5:
    return m_rxCurrentA;
  case 6:
    return m_rxCurrentA;
  }
  NS_FATAL_ERROR ("NrRadioEnergyModelEnb: undefined radio state " << state);
}


void
NrRadioEnergyModelEnb::SetCurrentA (double current)
{
  NS_LOG_FUNCTION (this << current);
  Time duration = Simulator::Now () - m_lastUpdateTime;

  double energyToDecrease = 0.0;
  double supplyVoltage = m_source->GetSupplyVoltage ();
  energyToDecrease = duration.GetSeconds () * current * supplyVoltage;

  // update total energy consumption
  m_totalEnergyConsumption += energyToDecrease;
  //m_totalEnergyConsumptionTrace (energyToDecrease, m_totalEnergyConsumption,m_currentState);

  // update last update time stamp
  m_lastUpdateTime = Simulator::Now ();
  // notify energy source
  m_source->UpdateEnergySource ();
}


double
NrRadioEnergyModelEnb::DoGetCurrentA (void) const
{
  return GetStateA (m_currentState);
}


}
