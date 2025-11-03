/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2021 IITKGP, INTEL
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
 * Author: Jay Jayatheerthan <jay.jayatheerthan@intel.com>
 * Author: Krishna Paul <krishna.paul@intel.com>
 * Author: Sandip Chakraborty <sandipchkraborty@gmail.com>
 */

#include "nr-radio-energy-model-enb-helper.h"
#include "ns3/nr-ue-net-device.h"
#include "ns3/nr-gnb-net-device.h"
//#include "ns3/mc-ue-net-device.h"
#include "ns3/nr-spectrum-phy.h"
#include "ns3/nr-phy.h"
#include "ns3/nr-gnb-phy.h"

namespace ns3{

NS_LOG_COMPONENT_DEFINE("NrRadioEnergyModelEnbHelper");
NrRadioEnergyModelEnbHelper::NrRadioEnergyModelEnbHelper ()
{
    m_radioEnergy.SetTypeId ("ns3::NrRadioEnergyModelEnb");
    m_depletionCallback.Nullify ();
    m_rechargedCallback.Nullify ();
}

NrRadioEnergyModelEnbHelper::~NrRadioEnergyModelEnbHelper ()
{
    
}

void
NrRadioEnergyModelEnbHelper::SetDepletionCallback (
    NrRadioEnergyModelEnb::NrRadioEnergyDepletionCallback callback )
{
    m_depletionCallback = callback;
}
void
NrRadioEnergyModelEnbHelper::SetRechargedCallback (
    NrRadioEnergyModelEnb::NrRadioEnergyRechargedCallback callback )
{
    m_rechargedCallback = callback;
}

Ptr<DeviceEnergyModel>
NrRadioEnergyModelEnbHelper::DoInstall(Ptr<NetDevice> device,
                                            Ptr<EnergySource> source) const
{
    NS_ASSERT (device != NULL);
    NS_ASSERT (source != NULL);
    std::string deviceName = device->GetInstanceTypeId ().GetName ();
    if (deviceName.compare ("ns3::NrGnbNetDevice") != 0)
    {
        NS_LOG_ERROR("Device is not of type EnbNetDevice");
    }

    Ptr<Node> node = device->GetNode ();
    Ptr<NrRadioEnergyModelEnb> model = m_radioEnergy.Create ()->GetObject<NrRadioEnergyModelEnb> ();
    NS_ASSERT (model != NULL);
    model->SetNode (node);
    Ptr<ns3::NrGnbNetDevice> mmwaveEnbDevice;
    mmwaveEnbDevice = DynamicCast<ns3::NrGnbNetDevice> (device);
    Ptr<ns3::NrGnbPhy> mmwavePhy;
    for (uint8_t Ccindex = 0; Ccindex < mmwaveEnbDevice->GetCcMapSize(); Ccindex++ )
	{

        mmwavePhy = mmwaveEnbDevice->GetPhy (Ccindex);
		Ptr<ns3::NrSpectrumPhy> mmwaveDlSpectrumPhy = mmwavePhy->GetSpectrumPhy();
		//Ptr<ns3::NrSpectrumPhy> mmwaveUlSpectrumPhy = mmwavePhy->GetSpectrumPhy ();
		mmwaveDlSpectrumPhy->TraceConnectWithoutContext ("StateWithBwp", MakeCallback (&NrRadioEnergyModelEnb::ChangeStateEvent, model));
		//mmwaveUlSpectrumPhy->TraceConnectWithoutContext ("State", MakeCallback (&NrRadioEnergyModelEnb::ChangeStateEvent, model));
		model->SetEnergyDepletionCallback (m_depletionCallback);
		model->SetEnergyRechargedCallback (m_rechargedCallback);
		source->AppendDeviceEnergyModel (model);
		model->SetEnergySource (source);
	}

    return model;
}
}
