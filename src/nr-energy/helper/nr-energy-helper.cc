/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2020 IITKGP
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
 * Author: Niloy Ganguly <gangulyniloy@gmail.com>
 * Author: Sandip Chakraborty <sandipchkraborty@gmail.com>
 */

#include "nr-energy-helper.h"
#include "ns3/nr-ue-net-device.h"
//#include "ns3/mc-ue-net-device.h"
#include "ns3/nr-spectrum-phy.h"
#include "ns3/nr-phy.h"
#include "ns3/nr-ue-phy.h"

namespace ns3{


NrRadioEnergyModelHelper::NrRadioEnergyModelHelper ()
{
    m_radioEnergy.SetTypeId ("ns3::NrRadioEnergyModel");
    m_depletionCallback.Nullify ();
    m_rechargedCallback.Nullify ();
}

NrRadioEnergyModelHelper::~NrRadioEnergyModelHelper ()
{
    
}

std::string
NrRadioEnergyModelHelper::GetBwpIds () const
{
  return m_BwpIds;
}

void
NrRadioEnergyModelHelper::SetBwpIds (std::string BwpIds)
{
  //NS_LOG_FUNCTION (this << BwpIds);
  m_BwpIds = BwpIds;
  std::string a = m_BwpIds;
  split(a, "|");
}

void
NrRadioEnergyModelHelper::split(std::string s, std::string del)
{
	//std::vector<int> myvector{};
	//myvector.push_back(6);
	BwpIdList={};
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
NrRadioEnergyModelHelper::SetDepletionCallback (
    NrRadioEnergyModel::NrRadioEnergyDepletionCallback callback )
{
    m_depletionCallback = callback;
}
void
NrRadioEnergyModelHelper::SetRechargedCallback (
    NrRadioEnergyModel::NrRadioEnergyRechargedCallback callback )
{
    m_rechargedCallback = callback;
}

Ptr<DeviceEnergyModel>
NrRadioEnergyModelHelper::DoInstall(Ptr<NetDevice> device,
                                            Ptr<EnergySource> source) const
{
    NS_ASSERT (device != NULL);
    NS_ASSERT (source != NULL);
    std::string deviceName = device->GetInstanceTypeId ().GetName ();
    if (deviceName.compare ("ns3::NrUeNetDevice") != 0)
    {

    }

    Ptr<Node> node = device->GetNode ();
    Ptr<NrRadioEnergyModel> model = m_radioEnergy.Create ()->GetObject<NrRadioEnergyModel> ();
    NS_ASSERT (model != NULL);
    model->SetNode (node);
    Ptr<ns3::NrUeNetDevice> mmwaveDevice;
    mmwaveDevice = DynamicCast<ns3::NrUeNetDevice> (device);
    //Ptr<ns3::McUeNetDevice> mcDevice;
    Ptr<ns3::NrUePhy> mmwavePhy;

    for (uint8_t Ccindex = 0; Ccindex < BwpIdList.size(); Ccindex++ )
    {
		mmwavePhy = mmwaveDevice->GetPhy (int(BwpIdList[Ccindex]));
		//Ptr<ns3::NrSpectrumPhy> mmwaveDlSpectrumPhy = mmwavePhy->GetSpectrumPhy();
	    Ptr<ns3::NrSpectrumPhy> mmwaveUlSpectrumPhy = mmwavePhy->GetSpectrumPhy ();
	    //mmwaveDlSpectrumPhy->TraceConnectWithoutContext ("State2", MakeCallback (&NrRadioEnergyModel::ChangeStateEvent,model));
	    mmwaveUlSpectrumPhy->TraceConnectWithoutContext ("StateWithBwp", MakeCallback (&NrRadioEnergyModel::ChangeStateEvent,model));
	    model->SetEnergyDepletionCallback (m_depletionCallback);
	    model->SetEnergyRechargedCallback (m_rechargedCallback);
	    source->AppendDeviceEnergyModel (model);
	    model->SetEnergySource (source);
    }

    return model;
}
}
