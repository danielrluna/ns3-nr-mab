/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2021 IITKGP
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
 * Author: Abhijit Mondal <abhijit.manpur@gmail.com>
 * Author: Basabdatta Palit <basabdatta.iitkgp@gmail.com>
 * Author: Sashank Bonda
 * Author: Jay Jayatheerthan 
 * Author: Sandip Chakraborty <sandipchkraborty@gmail.com>
 */
#include "ns3/simulator.h"
#include "ns3/trace-source-accessor.h"
#include "ns3/energy-source.h"
#include "nr-energy.h"
#include "ns3/log.h"
#include "ns3/config-store-module.h"
#include "ns3/config.h"

namespace ns3 {
NS_LOG_COMPONENT_DEFINE ("NrRadioEnergyModel");
NS_OBJECT_ENSURE_REGISTERED (NrRadioEnergyModel);

TypeId
NrRadioEnergyModel::GetTypeId (void)
{
    static TypeId tid = TypeId ("ns3::NrRadioEnergyModel")
        .SetParent<DeviceEnergyModel> ()
        .AddConstructor<NrRadioEnergyModel> ()
        .AddTraceSource ("TotalEnergyConsumption",
                        "Total energy consumption of the radio device.",
                        MakeTraceSourceAccessor (&NrRadioEnergyModel::m_totalEnergyConsumption),
                        "ns3::TracedValueCallback::Double")
        .AddTraceSource ("TotalEnergyConsumptionTrace",
                        "Total energy consumption of the radio device.",
                        MakeTraceSourceAccessor (&NrRadioEnergyModel::m_totalEnergyConsumptionTrace),
                        "ns3::NrRadioEnergyModel::SentTracedCallback")
        .AddAttribute ("SleepA",
                        "The default Sleep Current in Amperes.",
                        DoubleValue (0.045),
                        MakeDoubleAccessor (&NrRadioEnergyModel::SetSleepA,
                                            &NrRadioEnergyModel::GetSleepA),
                        MakeDoubleChecker<double> ())
        .AddAttribute ("RxCurrentA",
                        "The default Rx current in Amperes",
                        DoubleValue (0.350),
                        MakeDoubleAccessor (&NrRadioEnergyModel::SetRxCurrentA,
                                            &NrRadioEnergyModel::GetRxCurrentA),
                        MakeDoubleChecker<double> ())
        .AddAttribute ("RxCTRLCurrentA",
                        "The default Rx CTRL current in Amperes",
                        DoubleValue (0.175),
                        MakeDoubleAccessor (&NrRadioEnergyModel::SetRxCTRLCurrentA,
                                            &NrRadioEnergyModel::GetRxCTRLCurrentA),
                        MakeDoubleChecker<double> ())
        .AddAttribute ("TxCurrentA",
                        "The default Tx current in Amperes",
                        DoubleValue(0.350),
                        MakeDoubleAccessor (&NrRadioEnergyModel::SetTxCurrentA,
                                            &NrRadioEnergyModel::GetTxCurrentA),
                        MakeDoubleChecker<double> ())
  ;
  return tid;
}

NrRadioEnergyModel::NrRadioEnergyModel ()
:
 m_lastUpdateTime (Seconds(0.0))
{
    NS_LOG_FUNCTION (this);
    m_energyDepletionCallback.Nullify ();
    m_source = 0;
    m_currentState = 0;
    m_lastUpdateTime = Seconds (0);
}

NrRadioEnergyModel::~NrRadioEnergyModel ()
{
    NS_LOG_FUNCTION (this);
}

void
NrRadioEnergyModel::SetEnergySource (Ptr<EnergySource> source)
{
    NS_LOG_FUNCTION (this << source);
    NS_ASSERT (source != NULL);
    m_source = source;
}

void
NrRadioEnergyModel::SetNode (Ptr<Node> node)
{
  NS_LOG_FUNCTION (this << node);
  NS_ASSERT (node != NULL);
  m_node = node;
}

Ptr<Node>
NrRadioEnergyModel::GetNode () const
{
  NS_LOG_FUNCTION (this);
  return m_node;
}

double
NrRadioEnergyModel::GetTotalEnergyConsumption (void) const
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
NrRadioEnergyModel::GetSleepA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_SleepCurrentA;
}

void
NrRadioEnergyModel::SetSleepA (double SleepA)
{
  NS_LOG_FUNCTION (this << SleepA);
  m_SleepCurrentA = SleepA;
}


double 
NrRadioEnergyModel::GetRxCurrentA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_rxCurrentA;
}

void 
NrRadioEnergyModel::SetRxCurrentA (double rxCurrentA)
{
  NS_LOG_FUNCTION (this << rxCurrentA);
  m_rxCurrentA = rxCurrentA;
} 

double 
NrRadioEnergyModel::GetTxCurrentA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_txCurrentA;
}

void 
NrRadioEnergyModel::SetRxCTRLCurrentA (double rxCTRLCurrentA)
{
  NS_LOG_FUNCTION (this << rxCTRLCurrentA);
  m_rxCTRLCurrentA = rxCTRLCurrentA;
} 

double 
NrRadioEnergyModel::GetRxCTRLCurrentA (void) const
{
  NS_LOG_FUNCTION (this);
  return m_txCurrentA;
}

void 
NrRadioEnergyModel::SetTxCurrentA (double txCurrentA)
{
  NS_LOG_FUNCTION (this << txCurrentA);
  m_txCurrentA = txCurrentA;
}

void
NrRadioEnergyModel::SetEnergyDepletionCallback (
  NrRadioEnergyDepletionCallback callback
)
{
  NS_LOG_FUNCTION (this);
  if (callback.IsNull ())
  {
    NS_LOG_DEBUG ("NrRadioEnergyModel:Setting NULL energy depletion callback!");
  }
  m_energyDepletionCallback = callback;
}

void
NrRadioEnergyModel::SetEnergyRechargedCallback (
  NrRadioEnergyRechargedCallback callback
)
{
  NS_LOG_FUNCTION (this);
  if (callback.IsNull ())
  {
    NS_LOG_DEBUG ("NrRadioEnergyModel:Setting NULL energy recharged callback!");
  }
  m_energyRechargedCallback = callback;
}

void 
NrRadioEnergyModel::ChangeStateEvent(int32_t oldState, int32_t newState, int32_t BwpIndex)
{
  //ChangeState (newState);
  ChangeStateWithBwp (newState,BwpIndex);
}

void
NrRadioEnergyModel::ChangeStateWithBwp (int state, int32_t BwpIndex)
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
NrRadioEnergyModel::ChangeState (int state)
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
NrRadioEnergyModel::HandleEnergyDepletion (void)
{
  NS_LOG_FUNCTION (this);
  NS_LOG_DEBUG ("NrRadioEnergyModel:Energy is depleted!");
  // invoke energy depletion callback, if set.
  if (!m_energyDepletionCallback.IsNull ())
    {
      m_energyDepletionCallback ();
    }
}

void
NrRadioEnergyModel::HandleEnergyRecharged (void)
{
  NS_LOG_FUNCTION (this);
  NS_LOG_DEBUG ("NrRadioEnergyModel:Energy is recharged!");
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
NrRadioEnergyModel::DoDispose (void)
{
  NS_LOG_FUNCTION (this);
  m_source = NULL;
  m_energyDepletionCallback.Nullify ();
}

double
NrRadioEnergyModel::GetStateA (int state) const
{
  switch (state)
  {
  case 0:
    return m_SleepCurrentA;
  case 1:
    return m_txCurrentA;
  case 2:
    return m_rxCurrentA;
  case 3:
    return m_rxCTRLCurrentA;
  case 4:
    return m_rxCTRLCurrentA;
  case 5:
    return m_rxCTRLCurrentA;
  case 6:
    return m_rxCTRLCurrentA;
  }
  NS_FATAL_ERROR ("NrRadioEnergyModel: undefined radio state " << state);
}


void
NrRadioEnergyModel::SetCurrentA (double current)
{
  NS_LOG_FUNCTION (this << current);
  Time duration = Simulator::Now () - m_lastUpdateTime;

  double energyToDecrease = 0.0;
  double supplyVoltage = m_source->GetSupplyVoltage ();
  energyToDecrease = duration.GetSeconds () * current * supplyVoltage;
  // update total energy consumption
  m_totalEnergyConsumption += energyToDecrease;
  // update last update time stamp
  m_lastUpdateTime = Simulator::Now ();
  // notify energy source
  m_source->UpdateEnergySource ();
}


double
NrRadioEnergyModel::DoGetCurrentA (void) const
{
  return GetStateA (m_currentState);
}


}
