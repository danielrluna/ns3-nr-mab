/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 *   Copyright (c) 2019 Centre Tecnologic de Telecomunicacions de Catalunya (CTTC)
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License version 2 as
 *   published by the Free Software Foundation;
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 */

#include "ns3/core-module.h"
#include "ns3/config-store.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/internet-apps-module.h"
#include "ns3/applications-module.h"
#include "ns3/log.h"
#include "ns3/point-to-point-helper.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/nr-helper.h"
#include "ns3/nr-point-to-point-epc-helper.h"
#include "ns3/ipv4-global-routing-helper.h"
#include "ns3/config-store-module.h"
#include "ns3/nr-mac-scheduler-tdma-rr.h"
#include "ns3/nr-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/ideal-beamforming-algorithm.h"
#include <ns3/antenna-module.h>
#include <math.h>
#include <iomanip>
#include <ctime>
#include <time.h>
#include <numeric>

//Energy Module libraries
#include "ns3/energy-source-container.h"
#include "ns3/basic-energy-source-helper.h"
#include "ns3/nr-energy-helper.h"
#include "ns3/nr-radio-energy-model-enb-helper.h"

/**
 * \file cttc-nr-cc-bwp-demo.cc
 * \ingroup examples
 *
 * \brief Creates a NR TDD deployment with a configurable number of sites, UEs, downlink and uplink flows.
 *
 * This example describes how to setup a simulation using the 3GPP channel model
 * from TR 38.900. This example consists of configurable number of NR base stations
 * (gNBs) with an also configurable number of UEs attached to each gNB.
 *
 * In this example, the network operates in TDD in a given band. This band is
 * splited in a number of Component Carriers (CC). There are two methods to do
 * this separation: automatic or manual.
 * The automatic way divides the bandwidth in a given number of equally-sized
 * contiguous CCs. In the example, the number of contiguous CCs is 4, but can be
 * changed. In the manual way, the simulator user is free to create CCs and
 * bandwidth parts (BWPs) on their way. The helper will take care of validating
 * the customized spectrum allocation. The example provides 2 CCs, one with 2
 * BWPs and another one with one single BWP occupying the whole CC bandwidth.
 *
 * By default, the example uses the non-automatic spectrum division. The number
 * of gNBs and UEs is 1. The UE may generate 3 different flows in downlink and
 * other 3 flows in uplink. Each directional flow belongs to a different traffic
 * pattern, which is map to a unique BWP in the configuration, demonstrating that
 * carrier aggregation can be done in our module just by multiplexing flows on
 * different CCs.
 *
 * We provide a number of simulation parameters that can be configured in the
 * command line, such as the number of UEs per gNB or traffic flow directions.
 * Please have a look at the possible parameters to know what you can configure
 * through the command line.
 *
 * The example will print on-screen the end-to-end result of one (or two) flows,
 * With the default configuration, the example will create one DL flow per UE.
 * The example will print on-screen the end-to-end result of each flow,
 * as well as writing them on a file.
 *
 * \code{.unparsed}
$ ./waf --run "cttc-nr-bwp-demo --Help"
    \endcode
 */
using namespace ns3;

NS_LOG_COMPONENT_DEFINE ("NrMmtc-M1");
  std::ofstream m_TxTraceFile;
  std::string m_TxTraceFileName;
  std::ofstream m_RxPacketTraceFile;
  std::string m_RxPacketFileName;
  std::ofstream m_RxPacketsPerCellTraceFile;
  std::string m_RxPacketsPerCellFileName;
  std::ofstream m_UeSnrPerProcessedChunkTraceFile;
  std::string m_UeSnrPerProcessedChunkFileName;
  std::ofstream m_UeEnergyPerBwpTraceFile;
  std::string m_UeEnergyPerBwpFileName;
  std::ofstream m_GnbEnergyPerBwpTraceFile;
  std::string m_GnbEnergyPerBwpFileName;

 
  Ptr<Ipv4L3Protocol> m_ipv4; 
  uint32_t npackets=0;
  double hwindow=0;
  double lwindow=0;
  double oldHwindow;
  double oTime =0;
  double oTimeUe=0; //old Time
  uint16_t oCellIdUe = 0;
  uint16_t oRntiUe = 0;
  uint16_t TimeRntiUe =0;
  int oStateUe = 0;
  double oTimeGnb=0; //old Time
  uint16_t oCellIdGnb = 0;
  uint16_t oBwpIdGnb = 0;
  int oStateGnb = 0;
  int npackets_gNB [21] = {}; 
	double lwindow_gNB [21] = {};
	double hwindow_gNB [21] = {};
	double oldHwindow_gNB[21] = {};
  double UePreviousTimeRlWindow;
  std::vector<double> UePreviousTimeListRlWindow{};
  std::vector<double> UePreviousTimeListMetricWindow{};
  std::vector<uint8_t> ChosenBwpList{};
  std::vector<double> v_TotalEnergyConsumptionPerBwp{};
  std::vector<double> v_RxByte{};
  std::vector<double> v_RxDuration{};
  std::vector<double> v_RxTime{};
  std::vector<double> v_metric{};
  double MabV2Count = 0;
  double MabCount = 0;
  //CentralMab
  std::vector<double> QMab{};
  std::vector<double> NMab{};
  std::vector<std::string> UeBwpIds{};
  int trackAction;

  static ns3::GlobalValue g_simTime ("simTime",
                                   "Simulation Time.",
                                   ns3::DoubleValue (1),
                                   ns3::MakeDoubleChecker<double>());
  static ns3::GlobalValue g_window ("window",
                                  "Window of Moving Mean.",
                                   ns3::DoubleValue (0.1),
                                   ns3::MakeDoubleChecker<double>());
  static ns3::GlobalValue g_RlOn ("RlOn",
                                    "Whether or not Learning is ON.",
                                     ns3::BooleanValue (false),
                                     ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_RlCentral ("RlCentral",
                                      "Whether or not Learning is centralized.",
                                       ns3::BooleanValue (false),
                                       ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_MabOn ("MabOn",
                                  "Whether or not MAB is ON, make sure MabOnV2 is false when using this version.. Uses MAB equation if RandomSwitch is false",
                                   ns3::BooleanValue (false),
                                   ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_MabOnV2 ("MabOnV2",
                                    "Whether or not MABV2 is ON (valid only for CentralMab), make sure MabOn is false when using this version.",
                                     ns3::BooleanValue (false),
                                     ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_QlOn ("QlOn",
                                    "Whether or not QL is ON. Uses MAB equation if RandomSwitch is false",
                                     ns3::BooleanValue (false),
                                     ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_RandomSwitch ("RandomSwitch",
                                  "Switching Random Algorithm. Does not use the MAB equation, however uses random variable to select the bwp. MabOn should be true, if you want to use this.",
                                   ns3::BooleanValue (false),
                                   ns3::MakeBooleanChecker());
  static ns3::GlobalValue g_Epsilon ("Epsilon",
                                  "Epsilon",
                                   ns3::DoubleValue (0.01),
								   ns3::MakeDoubleChecker<double>());
  static ns3::GlobalValue g_Na ("Na",
                                 "no. of Actions",
                                 ns3::UintegerValue (2),
								 ns3::MakeUintegerChecker<uint16_t> ());
  static ns3::GlobalValue g_RlWindow ("RlWindow",
                                  "RL window where metrics are calculated (in s)",
                                   ns3::DoubleValue (0.1),
                                   ns3::MakeDoubleChecker<double>());
  static ns3::GlobalValue g_MetricWindow ("MetricWindow",
                                    "Metric window where metrics are calculated (in s)",
                                     ns3::DoubleValue (0.2),
                                     ns3::MakeDoubleChecker<double>());
  static ns3::GlobalValue g_kpi ("kpi",
                                    "EE(EnergyEfficiency) or PC (PowerConsumption)",
									 ns3::StringValue("EE"),
                                     ns3::MakeStringChecker());
  // To be used in tic toc time counter
	clock_t startTimer;
	time_t beginTimer;
	//
	// Implementation of tic, i.e., start time counter
	void
	tic()
	{
		beginTimer = time(&beginTimer);
		struct tm * timeinfo;
		timeinfo = localtime(&beginTimer);
		std::cout << "simulation start at: " << asctime(timeinfo) << std::endl;
	}
	// implementation of toc, i.e., stop time counter
	double
	toc()
	{
		time_t finishTimer = time(&finishTimer);
		double simTime = difftime(finishTimer, beginTimer) / 60.0;
		struct tm * timeinfo;
		timeinfo = localtime(&finishTimer);
		std::cout << "simulation finished at: " << asctime(timeinfo) << std::endl;
		//
		std::cout << "Time elapsed: " << simTime << " minutes" << std::endl;
		//
		return simTime;
	}

void
TraceSentPacket (std::string context, Ptr<const Packet> m_txTrace)
{
  //Vector position = model->GetPosition ();
  //NS_LOG_UNCOND (context << "Time Tx: " 
  //              << Simulator::Now ().GetSeconds () 
  //              << " Packet = " << m_txTrace);
  if (!m_TxTraceFile.is_open ())
    {
      m_TxTraceFileName = "TxSentTrace.txt";
      m_TxTraceFile.open (m_TxTraceFileName.c_str ());
      m_TxTraceFile << "Time" << std::endl;

      if (!m_TxTraceFile.is_open ())
        {
          NS_FATAL_ERROR ("Could not open tracefile");
        }
    }

  m_TxTraceFile << Simulator::Now () << std::endl;
}

void
TraceRxIpv4Packet (int gNBNum, NetDeviceContainer* ueNetDev, Ipv4InterfaceContainer* ueIpIface,const Ipv4Header & header, Ptr<const Packet> packet, uint32_t interface)
{
  //Vector position = model->GetPosition ();
  //NS_LOG_UNCOND (context << "Time Tx: " 
  //              << Simulator::Now ().GetSeconds () 
  //              << " Packet = " << m_txTrace);
	//double simTime = 30;
  //double window = 2;
  UintegerValue uintegerValue;
  DoubleValue doubleValue;
	GlobalValue::GetValueByName("simTime", doubleValue); // use optional NLOS equation
  double simTime = doubleValue.Get();
  GlobalValue::GetValueByName("window", doubleValue); // use optional NLOS equation
  double window = doubleValue.Get();
  std::cout << "Simulation Status: " << (Simulator::Now ().GetSeconds()/simTime)*100 << " %" << std::endl;

	int count = 0;
	int cellId;
	int ueNumScenario = (*ueNetDev).GetN();
	int v_cellid[ueNumScenario] = {};
	// Per gNB Variables
	int v_cellidGnb[gNBNum] = {};
	
  // Find CellIDs of all UEs
	for (uint32_t i=0; i < (*ueIpIface).GetN();i++)
	{
		Ptr<NrUeNetDevice> ueRx = DynamicCast<NrUeNetDevice> ((*ueNetDev).Get(i));
		int newcellId = ueRx->GetTargetEnb ()->GetCellId ();
		//std::cout << newcellId << std::endl;
		v_cellid [i] = newcellId;

	}
  // Getting uniques values of CellIDs
	std::sort(v_cellid, v_cellid + ueNumScenario);
	for (int i=0; i<ueNumScenario; i++)
	{
		while (i < ueNumScenario-1 && v_cellid[i] == v_cellid[i+1]){
			i++;
		}
		//std::cout<<v_cellid[i]<<std::endl;
		v_cellidGnb[count] = v_cellid[i];
		count++;
	}

  // Creating file for Windowed Metric
	if (!m_RxPacketTraceFile.is_open ())
	{
		m_RxPacketFileName = "RxPacketTraceWindowed.txt";
		m_RxPacketTraceFile.open (m_RxPacketFileName.c_str ());
		m_RxPacketTraceFile << "Time\t#Packets\tTput(bps)\tWSize\tHWin\tCellID" <<std::endl;
		oldHwindow = window;

		if (!m_RxPacketTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	}

  // Creating file for Overall Metric
	if (!m_RxPacketsPerCellTraceFile.is_open ())
	{
		m_RxPacketsPerCellFileName = "RxPacketPerCellTrace.txt";
		m_RxPacketsPerCellTraceFile.open (m_RxPacketsPerCellFileName.c_str ());
		m_RxPacketsPerCellTraceFile << "Time\tCellID" <<std::endl;
		
		if (!m_RxPacketsPerCellTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	}


	 for (uint32_t i=0; i < (*ueIpIface).GetN();i++)
	 {
		 if ((*ueIpIface).GetAddress(i) == header.GetSource())
		 {
			 Ptr<NrUeNetDevice> ueRx = DynamicCast<NrUeNetDevice> ((*ueNetDev).Get(i));
			 cellId = ueRx->GetTargetEnb ()->GetCellId ();
			 for (int j=0; j < gNBNum;j++)
			 {
				 if (cellId == v_cellidGnb[j])
				 {
					 hwindow_gNB[j] = std::ceil(Simulator::Now ().GetSeconds()/window)*window;
					 lwindow_gNB[j] = hwindow_gNB[j] - window;
					 if (oldHwindow_gNB[j] == hwindow_gNB[j])
					   {
						 npackets_gNB[j] += 1;
					   }
					   else
					   {
						 oldHwindow_gNB[j] = hwindow_gNB[j];
					     if ((lwindow_gNB[j] < Simulator::Now ().GetSeconds()) & (Simulator::Now ().GetSeconds() <= hwindow_gNB[j]))
					     {
					    	 double tput = npackets_gNB[j]*125*8/window;
					    	 m_RxPacketTraceFile << Simulator::Now ()
					                         << "\t" << npackets_gNB[j]
					                         << "\t" << tput
					                         << "\t" << window
					                         << "\t" << oldHwindow_gNB[j]
					 						 << "\t" << v_cellidGnb[j]
					                         << std::endl;
					    	 npackets_gNB[j] = 0;
					     }
					     if (simTime <= oldHwindow_gNB[j])
					       {
					    	 npackets_gNB[j] += 1;
					         double tput = npackets_gNB[j]*125*8/window;
					         m_RxPacketTraceFile << Simulator::Now ()
					                         << "\t" << npackets_gNB[j]
					                         << "\t" << tput
					                         << "\t" << window
											 << "\t" << oldHwindow_gNB[j]
					 						<< "\t" << v_cellidGnb[j]
					 						<< std::endl;
					         npackets_gNB[j] = 0;
					       }
					     npackets_gNB[j] += 1;
					   }

				 }
			 }
		 }
	  }
  
  for (uint32_t i=0; i < (*ueIpIface).GetN();i++)
	 {
		 if ((*ueIpIface).GetAddress(i) == header.GetSource())
		 {
			 Ptr<NrUeNetDevice> ueRx = DynamicCast<NrUeNetDevice> ((*ueNetDev).Get(i));
			 cellId = ueRx->GetTargetEnb ()->GetCellId ();
			 for (int j=0; j < gNBNum;j++)
			 {
				 if (cellId == v_cellidGnb[j])
				 {
            m_RxPacketsPerCellTraceFile << Simulator::Now ()
                                  << "\t" << v_cellidGnb[j]
                                  << std::endl;   
         }
       }
     }
   }
}


void
UeSnrPerProcessedChunk (NetDeviceContainer* ueNetDev,Ptr<NrHelper>* nrHelper, uint32_t i, double snr)
{
	//Creating file for Windowed Metric
	if (!m_UeSnrPerProcessedChunkTraceFile.is_open ())
	{
		m_UeSnrPerProcessedChunkFileName = "UeSnrPerProcessedChunk.txt";
		m_UeSnrPerProcessedChunkTraceFile.open (m_UeSnrPerProcessedChunkFileName.c_str ());
		m_UeSnrPerProcessedChunkTraceFile << "Time\trnti\tcellId\tsnr" <<std::endl;

		if (!m_UeSnrPerProcessedChunkTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	 }

   //std::cout << "i value: " << i << " snr: " << 10 * log10 (snr) << std::endl;
   //std::cout << "i value: " << i << std::endl;
  uint16_t cellId = (*nrHelper)->GetUePhy ((*ueNetDev).Get (i), 0)->GetCellId();
  uint16_t rnti = (*nrHelper)->GetUePhy ((*ueNetDev).Get (i), 0)->GetRnti();
  double currentTime = Simulator::Now ().GetNanoSeconds () / (double) 1e9;
  //std::cout << "RNTI: " << rnti << " cellId: " << cellId << " snr: " << 10 * log10 (snr) << std::endl;
  if (currentTime - oTime >= 0.01)
  {
    m_UeSnrPerProcessedChunkTraceFile << Simulator::Now ().GetNanoSeconds () / (double) 1e9
								 << "\t" << rnti
								 << "\t" << cellId
								 << "\t" << 10 * log10 (snr)
								 << std::endl;
    oTime = currentTime; // Reset the timer
  }
}

void
UeRssiPerProcessedChunk (double rssidBm)
{
  std::cout << "RSSI dBm: " << rssidBm << std::endl;
}

void
UeEnergyConsumptionUpdateRl (NetDeviceContainer* ueNetDev,Ptr<ns3::FlowMonitor> monitor, uint32_t i, double EnergyAdded,  double totalEnergyConsumption, int state, int32_t bwpindex)
{
	std::string strState;
  BooleanValue booleanValue;
  DoubleValue doubleValue;
  StringValue stringValue;
  
  GlobalValue::GetValueByName("MabOn", booleanValue); // use optional NLOS equation
  bool MabOn = booleanValue.Get();
  GlobalValue::GetValueByName("QlOn", booleanValue); // use optional NLOS equation
  bool QlOn = booleanValue.Get();
  GlobalValue::GetValueByName("RandomSwitch", booleanValue); // use optional NLOS equation
  bool RandomSwitch = booleanValue.Get();
  GlobalValue::GetValueByName("RlWindow", doubleValue); // use optional NLOS equation
  double RlWindow = doubleValue.Get();
  GlobalValue::GetValueByName("MetricWindow", doubleValue); // use optional NLOS equation
  double MetricWindow = doubleValue.Get();
  GlobalValue::GetValueByName("kpi", stringValue); // use optional NLOS equation
  std::string kpi = stringValue.Get();
  
  double currentTime { Simulator::Now ().GetSeconds () };
  double tput=0;
  //double metric=0;
  //double lastRxPacketTime; //Aplication start time
  //Creating file
	if (!m_UeEnergyPerBwpTraceFile.is_open ())
	{
		m_UeEnergyPerBwpFileName = "UeEnergyPerBwpTrace.txt";
		m_UeEnergyPerBwpTraceFile.open (m_UeEnergyPerBwpFileName.c_str ());
		m_UeEnergyPerBwpTraceFile << "Time\timsi\tTotalEnergyConsumption\tEnergyAdded\tState\tBwpId\tChosenBwp" <<std::endl;

		if (!m_UeEnergyPerBwpTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	 }

	//uint16_t cellId = (*nrHelper)->GetUePhy ((*ueNetDev).Get (i), 0)->GetCellId();
	//uint16_t rnti = (*nrHelper)->GetUePhy ((*ueNetDev).Get (i), 0)->GetRnti(); //there is a bug, showing more UEs than there is;
	//(*nrHelper)->GetUePhy ((*ueNetDev).Get (i), 0)->Get
	Ptr<NrUeNetDevice> nrUeDev = (*ueNetDev).Get (i)->GetObject <NrUeNetDevice> ();
	uint64_t imsi = nrUeDev->GetImsi ();
	Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
	v_TotalEnergyConsumptionPerBwp.at(i) += EnergyAdded;
	FlowMonitor::FlowStatsContainer stats = monitor->GetFlowStats ();
	//std::cout << "stats size: " << stats.size() << std::endl;

	if  (currentTime - UePreviousTimeListMetricWindow[i] >=MetricWindow)
	{
		if (kpi == "EE")
		{
			// Tput
			for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator iflow = stats.begin (); iflow != stats.end (); ++iflow)
			{
			  if (iflow->second.rxPackets > 0 && iflow->first == i+1 && currentTime>=0.4) // Application start time =0.4
			  {
				  v_RxDuration.at(i) = iflow->second.timeLastRxPacket.GetSeconds() - v_RxTime.at(i);
				  v_RxByte.at(i) = iflow->second.rxBytes - v_RxByte.at(i);
			  //std::cout << "  RxByte: " << v_RxByte.at(i) << " bytes\n";
				  tput = v_RxByte.at(i) * 8.0 / v_RxDuration.at(i) / 1000 / 1000;
				  v_RxTime.at(i) = iflow->second.timeLastRxPacket.GetSeconds();
				  v_RxByte.at(i) = iflow->second.rxBytes;
			  }
			}

			if (tput == 0 || v_RxDuration.at(i) == 0)
			{
				v_metric.at(i) = 0;
				v_TotalEnergyConsumptionPerBwp.at(i) =0;
				// it should do nothing, because if tput = 0 -> EE = 0 -> MetricValue = inf.
				//Also, it'd better do not "Run()", because if we use MetricValue = 0 for minimize/maximize, it can influence MAB response.
			}else
			{
				v_metric.at(i) = 1/(tput/v_TotalEnergyConsumptionPerBwp.at(i));
				//std::cout << "  tput: " << tput << " Mbps\n";
				//std::cout << "  Energy: " << v_TotalEnergyConsumptionPerBwp.at(i) << " J\n";
				//std::cout << "  EE: " << tput/v_TotalEnergyConsumptionPerBwp.at(i) << " Mbps/J\n";
				v_TotalEnergyConsumptionPerBwp.at(i) =0;
			}
		}else // kpi = PC
		{
			v_metric.at(i) = v_TotalEnergyConsumptionPerBwp.at(i);
			//std::cout << "  Energy: " << v_TotalEnergyConsumptionPerBwp.at(i) << " J\n";
			v_TotalEnergyConsumptionPerBwp.at(i) =0;
		}
		UePreviousTimeListMetricWindow[i] = currentTime;
		//std::cout << "UePreviousTimeListMetricWindow[i]" <<UePreviousTimeListMetricWindow[i] << std::endl;
		std::cout << "Metric Calculated" << std::endl;
	}


	if ((MabOn || QlOn) & (currentTime - UePreviousTimeListRlWindow[i] >=RlWindow))
	{
	  if  (RandomSwitch)
	  {
		  BwpUe->m_algorithm->RandomSwitch();
		  ChosenBwpList[i] = BwpUe->m_algorithm->GetBwpForEpsBearer(EpsBearer::NGBR_NRT_METERING);
		  UePreviousTimeListRlWindow[i] = currentTime;
		  TimeRntiUe = imsi;
      std::cout << "RS on" << std::endl;
    
    }else if (MabOn)
    {
    	if (v_metric.at(i) != 0)
    	{
    		BwpUe->m_algorithm->SetAttribute("MetricValue",DoubleValue(v_metric.at(i)));
    		BwpUe->m_algorithm->Run();

    	}

	    ChosenBwpList[i] = BwpUe->m_algorithm->GetBwpForEpsBearer(EpsBearer::NGBR_NRT_METERING);
	    UePreviousTimeListRlWindow[i] = currentTime;
	    TimeRntiUe = imsi;
	    std::cout << "  Mab on" << std::endl;
	    //std::cout << "  Chosen BWP " << std::to_string(ChosenBwpList[i]) << std::endl;

    }else if (QlOn)
    {
    	BwpUe->m_algorithm->SetAttribute("MetricValue",DoubleValue(v_metric.at(i)));
    	BwpUe->m_algorithm->Run();
		ChosenBwpList[i] = BwpUe->m_algorithm->GetBwpForEpsBearer(EpsBearer::NGBR_NRT_METERING);
		UePreviousTimeListRlWindow[i] = currentTime;
		TimeRntiUe = imsi;
		std::cout << "QL on" << std::endl;
    }  
	  //std::cout << "UePreviousTimeListRlWindow[i]" << UePreviousTimeListRlWindow[i] << std::endl;
	}

  switch (state)
  {
  case 0:
        strState = "IDLE";
        break;
      case 1:
        strState = "TX";
        break;
      case 2:
        strState = "RX_DATA";
        break;
      case 3:
        strState = "RX_DL_CTRL";
        break;
      case 4:
        strState = "RX_UL_CTRL";
        break;
      case 5:
        strState = "RX_UL_SRS";
        break;
      case 6:
        strState = "CCA_BUSY";
        break;
  }
	
  if (currentTime - oTimeUe >= 0.001 || imsi != oRntiUe ||  state != oStateUe)
  {
    m_UeEnergyPerBwpTraceFile << Simulator::Now ().GetNanoSeconds () / (double) 1e9
                              << "\t" << imsi
                              //<< "\t" << cellId
                              << "\t" << totalEnergyConsumption
                              << "\t" << EnergyAdded
                              << "\t" << strState
							                << "\t" << bwpindex
							                << "\t" << std::to_string(ChosenBwpList[i])
                              << std::endl;
    oTimeUe = currentTime; // Reset the timer
    //oCellIdUe = cellId;
    oRntiUe = imsi;
    oStateUe = state;

  }
  //Time currentTime = Simulator::Now ();
  //std::cout << currentTime.GetSeconds () << "," << totalnewEnergyConsumption << "," << (totalnewEnergyConsumption-totaloldEnergyConsumption) <<std::endl;
}

void
UeEnergyConsumptionUpdateRlCentral (NetDeviceContainer* ueNetDev,Ptr<ns3::FlowMonitor> monitor, uint32_t i, double EnergyAdded,  double totalEnergyConsumption, int state, int32_t bwpindex)
{
	std::string strState;
  UintegerValue uintegerValue;
  BooleanValue booleanValue;
  DoubleValue doubleValue;
  StringValue stringValue;

  GlobalValue::GetValueByName("MabOn", booleanValue); // use optional NLOS equation
  bool MabOn = booleanValue.Get();
  GlobalValue::GetValueByName("MabOnV2", booleanValue); // use optional NLOS equation
  bool MabOnV2 = booleanValue.Get();
  GlobalValue::GetValueByName("RandomSwitch", booleanValue); // use optional NLOS equation
  bool RandomSwitch = booleanValue.Get();
  GlobalValue::GetValueByName("RlWindow", doubleValue); // use optional NLOS equation
  double RlWindow = doubleValue.Get();
  GlobalValue::GetValueByName("MetricWindow", doubleValue); // use optional NLOS equation
  double MetricWindow = doubleValue.Get();
  GlobalValue::GetValueByName("Epsilon", doubleValue); // use optional NLOS equation
  double epsilon = doubleValue.Get();
  GlobalValue::GetValueByName("Na", uintegerValue); // use optional NLOS equation
  int Na = uintegerValue.Get();
  GlobalValue::GetValueByName("kpi", stringValue); // use optional NLOS equation
  std::string kpi = stringValue.Get();

  double currentTime { Simulator::Now ().GetSeconds () };
  double tput=0;
  bool ActivateRl=false;
  bool ActivateRlV2=false;
  uint32_t nUes = (*ueNetDev).GetN();
  //int trackAction=0;
  //double metric=0;
  //double lastRxPacketTime; //Aplication start time
  //Creating file
	if (!m_UeEnergyPerBwpTraceFile.is_open ())
	{
		m_UeEnergyPerBwpFileName = "UeEnergyPerBwpTrace.txt";
		m_UeEnergyPerBwpTraceFile.open (m_UeEnergyPerBwpFileName.c_str ());
		m_UeEnergyPerBwpTraceFile << "Time\timsi\tTotalEnergyConsumption\tEnergyAdded\tState\tBwpId\tChosenBwp" <<std::endl;

		if (!m_UeEnergyPerBwpTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	 }

	Ptr<NrUeNetDevice> nrUeDev = (*ueNetDev).Get (i)->GetObject <NrUeNetDevice> ();
	uint64_t imsi = nrUeDev->GetImsi ();
	//Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
	v_TotalEnergyConsumptionPerBwp.at(i) += EnergyAdded;
	FlowMonitor::FlowStatsContainer stats = monitor->GetFlowStats ();

	if  (currentTime - UePreviousTimeListMetricWindow[i] >=MetricWindow)
	{
		if (kpi == "EE")
		{
			// Tput
			for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator iflow = stats.begin (); iflow != stats.end (); ++iflow)
			{
			  if (iflow->second.rxPackets > 0 && iflow->first == i+1 && currentTime>=0.4) // Application start time =0.4
			  {
				  v_RxDuration.at(i) = iflow->second.timeLastRxPacket.GetSeconds() - v_RxTime.at(i);
				  v_RxByte.at(i) = iflow->second.rxBytes - v_RxByte.at(i);
			  //std::cout << "  RxByte: " << v_RxByte.at(i) << " bytes\n";
				  tput = v_RxByte.at(i) * 8.0 / v_RxDuration.at(i) / 1000 / 1000;
				  v_RxTime.at(i) = iflow->second.timeLastRxPacket.GetSeconds();
				  v_RxByte.at(i) = iflow->second.rxBytes;
			  }
			}

			if (tput == 0 || v_RxDuration.at(i) == 0)
			{
				v_metric.at(i) = 0;
				v_TotalEnergyConsumptionPerBwp.at(i) =0;
				// it should do nothing, because if tput = 0 -> EE = 0 -> MetricValue = inf.
				//Also, it'd better do not "Run()", because if we use MetricValue = 0 for minimize/maximize, it can influence MAB response.
			}else
			{
				v_metric.at(i) = 1/(tput/v_TotalEnergyConsumptionPerBwp.at(i));
				//std::cout << "  tput: " << tput << " Mbps\n";
				//std::cout << "  Energy: " << v_TotalEnergyConsumptionPerBwp.at(i) << " J\n";
				//std::cout << "  EE: " << tput/v_TotalEnergyConsumptionPerBwp.at(i) << " Mbps/J\n";
				v_TotalEnergyConsumptionPerBwp.at(i) =0;
			}
		}else // kpi = PC
		{
			v_metric.at(i) = v_TotalEnergyConsumptionPerBwp.at(i);
			//std::cout << "  Energy: " << v_TotalEnergyConsumptionPerBwp.at(i) << " J\n";
			v_TotalEnergyConsumptionPerBwp.at(i) =0;

		}
		UePreviousTimeListMetricWindow[i] = currentTime;
		//std::cout << "UePreviousTimeListMetricWindow[i]" <<UePreviousTimeListMetricWindow[i] << std::endl;
		std::cout << "Metric Calculated" << std::endl;

	}



	if (MabOnV2 && (currentTime - UePreviousTimeListRlWindow[i] >=RlWindow))
	{
		Ptr<NrUeNetDevice> nrUeDev2 = (*ueNetDev).Get (i)->GetObject <NrUeNetDevice> ();
		Ptr<BwpManagerUe> BwpUe2 = DynamicCast<BwpManagerUe> (nrUeDev2 ->GetBwpManager());

		if (v_metric.at(i) != 0)
		{

			BwpUe2->m_algorithm->SetAttribute("MetricValue",DoubleValue(v_metric.at(i)));
			BwpUe2->m_algorithm->Run();
			UintegerValue action;
			BwpUe2->m_algorithm->GetAttribute("ChosenAction",action);
			NMab[action.Get()] += 1;
			UePreviousTimeListRlWindow[i] = currentTime;
			std::cout << "Mab v2 Run" << std::endl;
			MabV2Count +=1;
			if (UePreviousTimeListMetricWindow.size() == MabV2Count )
			{
				ActivateRlV2 = true;
				MabV2Count = 0;
			}else
			{
				ActivateRlV2 = false;
			}

		}

		ChosenBwpList[i] = BwpUe2->m_algorithm->GetBwpForEpsBearer(EpsBearer::NGBR_NRT_METERING);
		TimeRntiUe = imsi;

		//std::cout << "  MabOnV2" << std::endl;
	}else if(MabOn && (currentTime - UePreviousTimeListRlWindow[i] >=RlWindow))
	{
		if (v_metric.at(i) != 0)
		{
			MabCount +=1;
			if (UePreviousTimeListMetricWindow.size() == MabCount )
			{
				ActivateRl = true;
				MabCount = 0;
			}else
			{
				ActivateRl = false;
			}
			UePreviousTimeListRlWindow[i] = currentTime;
		}

	}

	if (currentTime - UePreviousTimeRlWindow >=RlWindow)
	{
		//if (ActivateRl)

			if(RandomSwitch && ActivateRl)
			{
				int index = (rand() % Na);
				for (uint32_t iuser = 0; iuser < nUes; iuser++)
				{
					std::string del = "|";
					std::vector<uint8_t> BwpIdList{};
					int start = 0;
					int end = UeBwpIds.at(iuser).find(del);
					while (end != -1) {
						//std::cout << s.substr(start, end - start) << std::endl;
						//int num = std::stoi(s.substr(start, end - start));
						BwpIdList.push_back(std::stoi(UeBwpIds.at(iuser).substr(start, end - start)));
						start = end + del.size();
						end = UeBwpIds.at(iuser).find(del, start);
					}				//std::string teste = BwpUe ->m_algorithm->GetSwitchBwpIds();
					std::cout << "break" << std::endl;

					Ptr<NrUeNetDevice> nrUeDev2 = (*ueNetDev).Get (iuser)->GetObject <NrUeNetDevice> ();
					Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev2 ->GetBwpManager());
					BwpUe->m_algorithm->SetAttribute("BwpIdSelected",UintegerValue(BwpIdList.at(index)));
					//BwpIdSelected = BwpIdList[index];
				}
				UePreviousTimeRlWindow = currentTime;

			}else if (MabOn && ActivateRl)
			{
				double aggRate = std::accumulate(v_metric.begin(), v_metric.end(), 0.0)/v_metric.size();
				std::cout << "MabOn" << std::endl;

				//new method
				NMab[trackAction] += 1;
				QMab[trackAction] = QMab[trackAction] + (aggRate - QMab[trackAction])/NMab[trackAction];

				double e = (double) std::rand()/RAND_MAX;
				unsigned int A;

				if (e < epsilon){

					A = std::rand()%Na;
					epsilon /= 1.025;
				}
				else{

					std::vector<double>::iterator result;
					result = std::min_element(QMab.begin(),QMab.end());
					A=std::distance(QMab.begin(), result);
					//std::cout << "min element at: " << std::distance(QMab.begin(), result) << '\n';
				}


				for (uint32_t iuser = 0; iuser < nUes; iuser++)
				{
					Ptr<NrUeNetDevice> nrUeDev2 = (*ueNetDev).Get (iuser)->GetObject <NrUeNetDevice> ();
					Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev2 ->GetBwpManager());

					std::string del = "|";
					std::vector<uint8_t> BwpIdList{};
					int start = 0;
					int end = UeBwpIds.at(iuser).find(del);
					while (end != -1) {
						//std::cout << s.substr(start, end - start) << std::endl;
						//int num = std::stoi(s.substr(start, end - start));
						BwpIdList.push_back(std::stoi(UeBwpIds.at(iuser).substr(start, end - start)));
						start = end + del.size();
						end = UeBwpIds.at(iuser).find(del, start);
					}				//std::string teste = BwpUe ->m_algorithm->GetSwitchBwpIds();
					BwpUe->m_algorithm->SetAttribute("BwpIdSelected",UintegerValue(BwpIdList.at(A)));

				}


				//Next action e reset rates values
				trackAction = A;
				aggRate = 0;
				UePreviousTimeRlWindow = currentTime;

			}else if (MabOnV2 && ActivateRlV2)
			{
				//int ans = std::count(v_metric.begin(), v_metric.end(), 0);
				std::vector<double>::iterator result;
				int A;
				result = std::max_element(NMab.begin(),NMab.end());
				A=std::distance(NMab.begin(), result);
				std::cout << "A: "<< A << std::endl;
				UePreviousTimeRlWindow = currentTime;
				for (uint32_t iuser = 0; iuser < nUes; iuser++)
				{
					Ptr<NrUeNetDevice> nrUeDev2 = (*ueNetDev).Get (iuser)->GetObject <NrUeNetDevice> ();
					Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev2 ->GetBwpManager());

					std::string del = "|";
					std::vector<uint8_t> BwpIdList{};
					int start = 0;
					int end = UeBwpIds.at(iuser).find(del);
					while (end != -1) {
						//std::cout << s.substr(start, end - start) << std::endl;
						//int num = std::stoi(s.substr(start, end - start));
						BwpIdList.push_back(std::stoi(UeBwpIds.at(iuser).substr(start, end - start)));
						start = end + del.size();
						end = UeBwpIds.at(iuser).find(del, start);
					}				//std::string teste = BwpUe ->m_algorithm->GetSwitchBwpIds();
					BwpUe->m_algorithm->SetAttribute("BwpIdSelected",UintegerValue(BwpIdList.at(A)));
					BwpUe->m_algorithm->SetAttribute("ChosenAction",UintegerValue(A));

				}
				std::cout << "Bwp: "<< A << std::endl;
				std::cout << "MabV2 central: " << std::endl;
				std::fill(NMab.begin(), NMab.end(), 0);



			}

		//}

	}


	Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
	ChosenBwpList[i] = BwpUe->m_algorithm->GetBwpForEpsBearer(EpsBearer::NGBR_NRT_METERING);



  switch (state)
  {
  case 0:
        strState = "IDLE";
        break;
      case 1:
        strState = "TX";
        break;
      case 2:
        strState = "RX_DATA";
        break;
      case 3:
        strState = "RX_DL_CTRL";
        break;
      case 4:
        strState = "RX_UL_CTRL";
        break;
      case 5:
        strState = "RX_UL_SRS";
        break;
      case 6:
        strState = "CCA_BUSY";
        break;
  }

  if (currentTime - oTimeUe >= 0.001 || imsi != oRntiUe ||  state != oStateUe)
  {
    m_UeEnergyPerBwpTraceFile << Simulator::Now ().GetNanoSeconds () / (double) 1e9
                              << "\t" << imsi
                              //<< "\t" << cellId
                              << "\t" << totalEnergyConsumption
                              << "\t" << EnergyAdded
                              << "\t" << strState
							                << "\t" << bwpindex
							                << "\t" << std::to_string(ChosenBwpList[i])
                              << std::endl;
    oTimeUe = currentTime; // Reset the timer
    //oCellIdUe = cellId;
    oRntiUe = imsi;
    oStateUe = state;

  }



  //Time currentTime = Simulator::Now ();
  //std::cout << currentTime.GetSeconds () << "," << totalnewEnergyConsumption << "," << (totalnewEnergyConsumption-totaloldEnergyConsumption) <<std::endl;
}

void
GnbEnergyConsumptionUpdate (Ptr<NrHelper>* nrhelper,NetDeviceContainer* gnbNetDev, uint32_t i, double EnergyAdded,  double totalEnergyConsumption, int state,int32_t bwpindex)
{
	std::string strState;
  //Creating file
	if (!m_GnbEnergyPerBwpTraceFile.is_open ())
	{
		m_GnbEnergyPerBwpFileName = "GnbEnergyPerBwpTrace.txt";
		m_GnbEnergyPerBwpTraceFile.open (m_GnbEnergyPerBwpFileName.c_str ());
		m_GnbEnergyPerBwpTraceFile << "Time\tbwpId\tcellId\tTotalEnergyConsumption\tEnergyAdded\tState" <<std::endl;

		if (!m_GnbEnergyPerBwpTraceFile.is_open ())
		{
			NS_FATAL_ERROR ("Could not open tracefile");
		}
	 }

	uint16_t cellId = (*nrhelper)->GetGnbPhy ((*gnbNetDev).Get (i), bwpindex)->GetCellId();
	//uint16_t BwpId = (*nrhelper)->GetGnbPhy ((*ueNetDev).Get (i), 0)->GetBwpId();
	uint64_t imsi = 0; // not implemented
  switch (state)
  {
    case 0:
      strState = "IDLE";
      break;
    case 1:
      strState = "TX";
      break;
    case 2:
      strState = "RX_DATA";
      break;
    case 3:
      strState = "RX_DL_CTRL";
      break;
    case 4:
      strState = "RX_UL_CTRL";
      break;
    case 5:
      strState = "RX_UL_SRS";
      break;
    case 6:
      strState = "CCA_BUSY";
      break;
  }
  double currentTime { Simulator::Now ().GetSeconds () };
 if (currentTime - oTimeGnb >= 0.001 ||  state != oStateGnb || bwpindex  != oBwpIdGnb)
  {
	  m_GnbEnergyPerBwpTraceFile << Simulator::Now ().GetNanoSeconds () / (double) 1e9
									 << "\t" << imsi
									 << "\t" << cellId
									 << "\t" << totalEnergyConsumption
									 << "\t" << EnergyAdded
									 << "\t" << strState
									 << "\t" << bwpindex
									 << std::endl;
    oTimeGnb = currentTime; // Reset the timer
    //oCellIdGnb = cellId;
    //oBwpIdGnb = BwpId;
    oStateGnb = state;
  }


  //Time currentTime = Simulator::Now ();
  //std::cout << currentTime.GetSeconds () << "," << totalnewEnergyConsumption << "," << (totalnewEnergyConsumption-totaloldEnergyConsumption) <<std::endl;
}


void
DataRateChange (ApplicationContainer* clientApps, uint32_t nUEs, std::string DataRate2Change, std::string del)
{
	std::string Lambda;
	std::vector<double> DataRate2ChangeVector{};
	int start = 0;
	int end = DataRate2Change.find(del);
  double TxOfferedSelected;
	while (end != -1)
	{
		//std::cout << s.substr(start, end - start) << std::endl;
		//int num = std::stoi(s.substr(start, end - start));
		DataRate2ChangeVector.push_back(std::stod(DataRate2Change.substr(start, end - start)));
		start = end + del.size();
		end = DataRate2Change.find(del, start);
	}

	int index = (rand() % DataRate2ChangeVector.size());
	if (DataRate2ChangeVector.size() == 2) // if only two values, there should be no random choice
  {
    TxOfferedSelected = DataRate2ChangeVector[1];
  }else
  {
    TxOfferedSelected = DataRate2ChangeVector[index];
  }
  
  
	if (TxOfferedSelected == 50000)
	{
		Lambda = "0.012";
	}else if (TxOfferedSelected == 100000)
	{
		Lambda = "0.005";
	}else if (TxOfferedSelected == 200000)
	{
		Lambda = "0.002";
	}else if (TxOfferedSelected == 300000)
	{
		Lambda = "0.001";
	}else if (TxOfferedSelected == 400000)
	{
		Lambda = "0.0005";
	}else if (TxOfferedSelected == 500000)
	{
		Lambda = "0.00025";
	}else
	{
		Lambda = "0.00025";
		std::cout << "TxOffered Max: 500 kbps. Need to tune app helper parameters." << std::endl;
	}

	for(uint32_t inUes=0; inUes < nUEs; inUes++ )
	{
		clientApps->Get(inUes)->SetAttribute ("OffTime", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
	}

}

int
main (int argc, char *argv[])
{
	//RngSeedManager::SetRun (1864665666544074);   // Changes run number from default of 1 to 7
	tic();
  unsigned int ueNumScenario = 4;
  double Isd = 0; // 0 for default
  uint32_t nBwps;
  uint32_t bwpId = 0;

  double centralFrequencyBand = 2350e6; //n40
  double bandwidthBand = 100e6;
  
  uint16_t numerology = 0; //numerology for contiguous case
  uint16_t BwpConfiguration = 1;
  uint16_t remBwpId = 0;
  double BwpBand = 72e6;

  bool UlMode = true;
  bool Shadowing = false;
  bool ChannelUpdate = false;
  
  std::string pattern = "F|F|F|F|F|F|F|F|F|F|F|F|F|F|"; // Pattern can be e.g. "DL|S|UL|UL|DL|DL|S|UL|UL|DL|"

  double totalTxPower = 26;
  double totalUePower = 23;
  double DowntiltAngleDegree = 0.0;
  double BearingAngleTilt = -30.0;

  // Beamforming
  double beamSearchAngleStep = 10.0;
  std::string AmcModel = "ShannonModel";
  std::string errorModel = "ns3::NrEesmCcT1";
  std::string OperationMode = "TDD";
  std::string TrafficModel = "TriggeredReport"; // TriggeredReport or RegularReport
  uint16_t NumElementsAntennaGnb = 2;
  
  // ULPC
  double UlpcAlpha = 0.7;
  int UlpcP0 = -70;
  
  // App
  uint32_t PacketSize = 125;
  double interval = 60;
  double lambdaUll = 1.0/interval;
  double udpAppStartTime = 0.4; //seconds
  std::string Lambda = "0.01";
  std::string Lambda2ndHalf = "0.005";
  //std::string TxOffered = "50000|100000|200000|300000|400000|500000|"; //bps
  std::string TxOffered = "50000|400000|"; //bps
  bool RandomDataRate = true;
  double Interval2ChangeRate = 15; //s
  
  //Scenario
  std::string scenario = "UmaLos";
  bool useFixedMcs = false;
  BandwidthPartInfo::Scenario m_deployScenario {BandwidthPartInfo::UMa};

  // REM
  bool RemMode = false;
  bool logging = false;

  //CellCenter
  bool CellCenterPos = false;

  std::string UlpcTs = "TS38.213"; // TS38.213 (NR) or TS36.213 (LTE) 
  std::string simTag = "default";
  std::string outputDir = "./";
  std::string outputDir2 = "Results/";

  std::ifstream src;
  std::fstream dst;

  // MAB | QL
  //double Epsilon = 0.01;
  //int Na = 2;
  std::string SwitchBwpIds = "1-4"; //if "1-4" BWP BA will only work on config 1 e 4;
  
  UintegerValue uintegerValue;
  DoubleValue doubleValue;
  BooleanValue booleanValue;
  StringValue stringValue;
  CommandLine cmd;
  
  cmd.AddValue ("ueNumScenario",
                "The number of UE per gNb in multiple-ue topology",
				        ueNumScenario);
  cmd.AddValue ("Isd",
                "Inter-Site Distance",
				        Isd);
  cmd.AddValue ("centralFrequencyBand",
                "The system frequency to be used in band 1",
                centralFrequencyBand);
  cmd.AddValue ("bandwidthBand",
                "The system bandwidth to be used in band 1",
                bandwidthBand);
  cmd.AddValue ("BwpConfiguration",
                "Simulate with contiguous CC or non-contiguous CC example",
                BwpConfiguration);
  cmd.AddValue ("BwpBand",
                "if MabOn is true, use the full bandwidth. If not, use the value defined for each bwp; ",
                BwpBand);
  cmd.AddValue ("remBwpId",
                "REM BWP",
                remBwpId);
  cmd.AddValue ("scenario",
                "3GPP Pathloss Scenario",
				        scenario);
  cmd.AddValue ("Shadowing",
                "Enable or disable Shadowing",
				        Shadowing);
  cmd.AddValue ("ChannelUpdate",
                "Enable or disable ChannelUpdate",
				        ChannelUpdate);
  cmd.AddValue ("AmcModel",
                "ErrorModel or ShannonModel",
                AmcModel);
  cmd.AddValue ("errorModel",
                "Error Model Type",
                errorModel);
  cmd.AddValue ("totalTxPower",
                "Total Tx Power",
				        totalTxPower);
  cmd.AddValue ("totalUePower",
                "Total UE Power",
				        totalUePower);
  cmd.AddValue ("DowntiltAngleDegree",
                "DowntiltAngleDegree",
				        DowntiltAngleDegree);
  cmd.AddValue ("BearingAngleTilt",
                "BearingAngleTilt",
				        BearingAngleTilt);
  cmd.AddValue ("NumElementsAntennaGnb",
                "NumElementsAntenna of Rows and Columns of gNB",
				        NumElementsAntennaGnb);
  cmd.AddValue ("UlMode",
                "Enable UL (DL disabled) or Disable UL (DL enabled)",
				        UlMode);
  cmd.AddValue ("RemMode",
                "Enable REM MODE",
				        RemMode);
  cmd.AddValue ("CellCenterPos",
                "Enable Cell Center Position Allocator (default) or gNB Center Position Allocator",
				        CellCenterPos);
  cmd.AddValue ("TrafficModel",
                "TrafficModel for UL",
				        TrafficModel);
  cmd.AddValue ("numerology",
                "Numerology to be used in contiguous case",
                numerology);
  cmd.AddValue ("PacketSize",
                "packet size in bytes to be used by ultra low latency traffic",
				        PacketSize);
  cmd.AddValue ("interval",
                "interval to be used in Regular Report model traffic",
				        interval);
  cmd.AddValue ("TxOffered",
                "TxOffered to be used in Triggered Report model traffic",
                TxOffered);
  cmd.AddValue ("Interval2ChangeRate",
                  "Interval used for defining when datarates changes",
				       Interval2ChangeRate);
  cmd.AddValue ("UlpcAlpha",
                "UlpcAlpha",
				        UlpcAlpha);
  cmd.AddValue ("UlpcP0",
                "UlpcP0",
				        UlpcP0);
  cmd.AddValue ("useFixedMcs",
                "Fixed MCS",
				        useFixedMcs);
  cmd.AddValue ("UlpcTs",
                "Uplink Power Control TS",
				        UlpcTs);
  cmd.AddValue ("pattern",
                "TDD Pattern",
				        pattern);
  cmd.AddValue ("SwitchBwpIds",
                "All the UEs will have the BWPs informed attached instead of the uniform distributed",
				        SwitchBwpIds);
  cmd.AddValue("RandomDataRate",
		  	  	"Whether or not dynamically change data rate during simulation (need to establish datarates previously with DataRate2Change)",
				  RandomDataRate);
  cmd.AddValue ("logging",
                "Enable logging",
                logging);
  cmd.AddValue ("simTag",
                "tag to be appended to output filenames to distinguish simulation campaigns",
                simTag);
  cmd.AddValue ("outputDir",
                "directory where to store simulation results",
                outputDir);
  cmd.AddValue ("outputDir2",
                "second directory where to store simulation results",
                outputDir2);

  cmd.Parse (argc, argv);
  // Settting the Global Variables
  ConfigStore inputConfig;
  inputConfig.ConfigureDefaults ();

  GlobalValue::GetValueByName("simTime", doubleValue); // use optional NLOS equation
  double simTime = doubleValue.Get();
  GlobalValue::GetValueByName("window", doubleValue); // use optional NLOS equation
  double window = doubleValue.Get();
  GlobalValue::GetValueByName("RlOn", booleanValue); // use optional NLOS equation
  bool RlOn = booleanValue.Get();
  GlobalValue::GetValueByName("RlCentral", booleanValue); // use optional NLOS equation
  bool RlCentral = booleanValue.Get();
  GlobalValue::GetValueByName("MabOn", booleanValue); // use optional NLOS equation
  bool MabOn = booleanValue.Get();
  GlobalValue::GetValueByName("MabOnV2", booleanValue); // use optional NLOS equation
  bool MabOnV2 = booleanValue.Get();
  GlobalValue::GetValueByName("QlOn", booleanValue); // use optional NLOS equation
  bool QlOn = booleanValue.Get();
  GlobalValue::GetValueByName("RandomSwitch", booleanValue); // use optional NLOS equation
  bool RandomSwitch = booleanValue.Get();
  GlobalValue::GetValueByName("RlWindow", doubleValue); // use optional NLOS equation
  double RlWindow = doubleValue.Get();
  GlobalValue::GetValueByName("MetricWindow", doubleValue); // use optional NLOS equation
  double MetricWindow = doubleValue.Get();
  GlobalValue::GetValueByName("Epsilon", doubleValue); // use optional NLOS equation
  double epsilon = doubleValue.Get();
  GlobalValue::GetValueByName("Na", uintegerValue); // use optional NLOS equation
  int Na = uintegerValue.Get();
  GlobalValue::GetValueByName("kpi", stringValue); // use optional NLOS equation
  std::string kpi = stringValue.Get();

  cmd.Parse (argc, argv);   // parse again so you can override input file default values via command line
  // Updating values after parse

  std::vector<double> TxOfferedVector{};
  std::string del = "|";
  int start = 0;
  int end = TxOffered.find(del);
  while (end != -1)
  {
	  TxOfferedVector.push_back(std::stod(TxOffered.substr(start, end - start)));
	  start = end + del.size();
	  end = TxOffered.find(del, start);
  }
  
  double TxOfferedSelected = TxOfferedVector[0]; //setting first datarate to be used by the helper

  if (TxOfferedSelected == 50000)
  {
	  Lambda = "0.012";
  }else if (TxOfferedSelected == 100000)
  {
	  Lambda = "0.005";
  }else if (TxOfferedSelected == 200000)
  {
	  Lambda = "0.002";
  }else if (TxOfferedSelected == 300000)
  {
	  Lambda = "0.001";
  }else if (TxOfferedSelected == 400000)
  {
	  Lambda = "0.0005";
  }else if (TxOfferedSelected == 500000)
  {
	  Lambda = "0.00025";
  }else
  {
	  Lambda = "0.00025";
	  std::cout << "TxOffered Max: 500 kbps. Need to tune app helper parameters." << std::endl;
  }
  lambdaUll =  1.0/interval;

  std::ostringstream stream0,stream1,stream2,stream3,stream4,stream5,stream6,stream7,stream8,stream9,stream10,stream11,stream12,stream13;
  stream0 << std::fixed;
  stream0 << std::setprecision(0);
  stream1 << std::fixed;
  stream1 << std::setprecision(0);
  stream2 << std::fixed;
  stream2 << std::setprecision(0);
  stream3 << std::fixed;
  stream3 << std::setprecision(0);
  stream4 << std::fixed;
  stream4 << std::setprecision(2);
  stream5 << std::fixed;
  stream5 << std::setprecision(2);
  stream6 << std::fixed;
  stream6 << std::setprecision(0);
  stream7 << std::fixed;
  stream7 << std::setprecision(0);
  stream8 << std::fixed;
  stream8 << std::setprecision(0);
  stream9 << std::fixed;
  stream9 << std::setprecision(2);
  stream10 << std::fixed;
  stream10 << std::setprecision(2);
  stream11 << std::fixed;
  stream11 << std::setprecision(2);
  stream12 << std::fixed;
  stream12 << std::setprecision(2);
  stream13 << std::fixed;
  stream13 << std::setprecision(2);

  std::string NameFile;
  
  stream0 << simTime;
  std::string ssimTime = stream0.str();
  
  stream1 << centralFrequencyBand/1e6;
  std::string sCentralFreqBand = stream1.str();
  
  stream2 << bandwidthBand/1e6;
  std::string sBandwidthBand = stream2.str();
  
  stream3 << interval;
  std::string sinterval = stream3.str();

  stream4 << BwpBand/1e6;
  std::string sBwpBand = stream4.str();

  stream5 << Interval2ChangeRate;
  std::string sInterval2ChangeRate = stream5.str();

  //stream10 << TxOffered2ndHalf/1e3;
  //std::string sTxOffered2ndHalf = stream10.str();

  stream6 << totalTxPower;
  std::string stotalTxPower = stream6.str();

  stream7 << totalUePower;
  std::string stotalUePower = stream7.str();

  stream8 << DowntiltAngleDegree;
  std::string sDowntiltAngleRad = stream8.str();

  stream9 << BearingAngleTilt;
  std::string sBearingAngleTilt = stream9.str();

  stream11 << epsilon;
  std::string sEpsilon = stream11.str();

  stream12 << RlWindow;
  std::string sRlWindow = stream12.str();

  stream13 << MetricWindow;
  std::string sMetricWindow = stream13.str();

  std::string sueNumScenario = std::to_string(ueNumScenario);
  std::string sPacketSize = std::to_string(PacketSize);
  std::string snumerology = std::to_string(numerology);
  std::string sBwpConfiguration = std::to_string(BwpConfiguration);
  std::string sShadowing = std::to_string(Shadowing);
  std::string sChannelUpdate = std::to_string(ChannelUpdate);
  std::string sUlMode = std::to_string(UlMode);
  std::string sRemMode = std::to_string(RemMode);
  std::string sNa = std::to_string(Na);
  std::string sRlOn = std::to_string(RlOn);
  std::string sRlCentral = std::to_string(RlCentral);
  std::string sMabOn = std::to_string(MabOn);
  std::string sMabOnV2 = std::to_string(MabOnV2);
  std::string sQlOn = std::to_string(QlOn);
  std::string sRandomSwitch = std::to_string(RandomSwitch);

  NameFile = "Results";
  
  
  std::cout << "################ Simulation Parameters: ################" << std::endl; 
  std::cout << "    SimTime: " << simTime << "s" << std::endl;
  std::cout << "    Window: " << window << "s" << std::endl;
  std::cout << "############# Scenario: #############" << std::endl; 
  std::cout << "    UE in Scenario: " << sueNumScenario << std::endl;
  std::cout << "    Inter-Site Distance: " << Isd << " m" << std::endl;
  std::cout << "    Central Frequency Band: " << sCentralFreqBand << " MHz" << std::endl;
  std::cout << "    Bandwidth Band: " << sBandwidthBand << " MHz" << std::endl;
  std::cout << "    BWP Configuration: " << BwpConfiguration << std::endl;
  std::cout << "    BWP Band: " << sBwpBand << std::endl;
  std::cout << "    3GPP Scenario Pathloss: " << scenario << std::endl;
  std::cout << "    Shadowing: " << sShadowing << std::endl;
  std::cout << "    ChannelUpdate: " << sChannelUpdate << std::endl;
  std::cout << "    AmcModel: " << AmcModel << std::endl;
  std::cout << "    Error Model Type: " << errorModel << std::endl;
  std::cout << "    totalTxPower: " << stotalTxPower << " dBm"<< std::endl;
  std::cout << "    totalUePower: " << stotalUePower << " dBm"<< std::endl;
  std::cout << "    DowntiltAngleDegree: " << sDowntiltAngleRad << " º"<< std::endl;
  std::cout << "    BearingAngleTilt: " << sBearingAngleTilt << " º"<< std::endl;
  std::cout << "    NumElementsAntennaGnb: " << NumElementsAntennaGnb << std::endl;
  std::cout << "    UlMode: " << sUlMode << std::endl;
  std::cout << "    RemMode: " << sRemMode << std::endl;
  std::cout << "    CellCenterPos: " << CellCenterPos << std::endl;
  std::cout << "    TrafficModel: " << TrafficModel << " (only valid if UlMode enabled)" << std::endl;
  std::cout << "    Numerology: " << snumerology << std::endl;
  std::cout << "    FixedMcs: " << useFixedMcs << std::endl;
  std::cout << "    UlpcTs: " << UlpcTs << std::endl;
  std::cout << "    UlpcAlpha: " << UlpcAlpha << std::endl;
  std::cout << "    UlpcP0: " << UlpcP0 << std::endl;
  std::cout << "    pattern: " << pattern << std::endl;
  std::cout << "############# Traffic: #############" << std::endl; 
  std::cout << "    PacketSize: " << sPacketSize << std::endl;
  std::cout << "    Interval: " << sinterval << "s (only valid if traffic is 'RegularReport') " << std::endl;
  std::cout << "    TxOffered: " << TxOffered << " kbps (only valid if traffic is 'TriggeredReport') " << std::endl;
  std::cout << "    RandomDataRate: " << RandomDataRate << std::endl;
  std::cout << "    Interval2ChangeRate: " << sInterval2ChangeRate << " s" << std::endl;
  std::cout << "############# Machine Learning: #############" << std::endl; 
  std::cout << "    RlOn: " << sRlOn << std::endl;
  std::cout << "    RlCentral: " << sRlCentral << std::endl;
  std::cout << "    MabOn: " << sMabOn << std::endl;
  std::cout << "    MabOnV2: " << sMabOnV2 << std::endl;
  std::cout << "    RandomSwitch: " << sRandomSwitch << std::endl;
  std::cout << "    QlOn: " << sQlOn << std::endl;
  std::cout << "    Epsilon: " << sEpsilon << std::endl;
  std::cout << "    Na: " << sNa << std::endl;
  std::cout << "    SwitchBwpIds: " << SwitchBwpIds << std::endl;
  std::cout << "    RlWindow: " << sRlWindow << " s"<< std::endl;
  std::cout << "    MetricWindow: " << sMetricWindow << " s"<< std::endl;
  std::cout << "    kpi: " << kpi << std::endl;

  std::cout << "####################### RESULTS ########################" << std::endl;

 // enable logging or not
  if (logging)
    {
      LogComponentEnable ("Nr3gppPropagationLossModel", LOG_LEVEL_ALL);
      LogComponentEnable ("Nr3gppBuildingsPropagationLossModel", LOG_LEVEL_ALL);
      LogComponentEnable ("Nr3gppChannel", LOG_LEVEL_ALL);
      LogComponentEnable ("UdpClient", LOG_LEVEL_INFO);
      LogComponentEnable ("UdpServer", LOG_LEVEL_INFO);
      LogComponentEnable ("LtePdcp", LOG_LEVEL_INFO);
    }
  //LogComponentEnable ("NrMacSchedulerNs3", LOG_LEVEL_INFO);
  LogComponentEnable ("NrRadioEnvironmentMapHelper", LOG_LEVEL_WARN);
  Config::SetDefault ("ns3::LteRlcUm::MaxTxBufferSize", UintegerValue (999999999));
  Config::SetDefault ("ns3::NrUePowerControl::TSpec", StringValue (UlpcTs));
  Config::SetDefault ("ns3::NrUePowerControl::PoNominalPusch", IntegerValue (UlpcP0));
  Config::SetDefault ("ns3::NrUePowerControl::Alpha", DoubleValue (UlpcAlpha));
  Config::SetDefault ("ns3::NrUePhy::EnableUplinkPowerControl", BooleanValue (true));
  //Config::SetDefault ("ns3::IsotropicAntennaModel::Gain", DoubleValue (8));

  
  //Creating grid with 21 Sites
  HexagonalGridScenarioHelper gridScenario;
  gridScenario.SetSectorization (HexagonalGridScenarioHelper::TRIPLE);
  gridScenario.SetNumRings(1);
  gridScenario.SetUtNumber (ueNumScenario);
  
  if (scenario == "Uma") // parameters based on TR 38.901 full calibration for RMa, UMa, UMi
    {
      m_deployScenario = BandwidthPartInfo::UMa;
      gridScenario.SetUMaParameters();
    }
  else if (scenario == "UmaLos")
    {
      gridScenario.SetUMaParameters();
      m_deployScenario = BandwidthPartInfo::UMa_LoS;
      std::cout << scenario <<std::endl;
    }
  else if (scenario == "UmaNlos")
    {
      gridScenario.SetUMaParameters();
      m_deployScenario = BandwidthPartInfo::UMa_nLoS;
    }
  else if (scenario == "Rma")
    {
      gridScenario.SetRMaParameters();
      m_deployScenario = BandwidthPartInfo::RMa;
    }
  else if (scenario == "RmaLos")
    {
      gridScenario.SetRMaParameters();
      m_deployScenario = BandwidthPartInfo::RMa_LoS;
    }
  else if (scenario == "RmaNlos")
    {
      gridScenario.SetRMaParameters();
      m_deployScenario = BandwidthPartInfo::RMa_nLoS;
    }
  else if (scenario == "Umi")
    {
      gridScenario.SetUMiParameters();;
      m_deployScenario = BandwidthPartInfo::UMi_StreetCanyon;
    }
  else if (scenario == "UmiLos")
    {
      gridScenario.SetUMiParameters();
      m_deployScenario = BandwidthPartInfo::UMi_StreetCanyon_LoS;
    }
  else if (scenario == "UmiNlos")
    {
      gridScenario.SetUMiParameters();
      m_deployScenario = BandwidthPartInfo::UMi_StreetCanyon_nLoS;
    }
  else
    {
      NS_ABORT_MSG ("Not supported scenario:" << scenario);
    }

  if (Isd>0)
  {
    gridScenario.m_isd = Isd;
  }
  
  if (CellCenterPos)
  {
    gridScenario.CreateScenario ();
  }else
  {
    gridScenario.CreateScenarioGnbCenter ();

  }
  
  
  unsigned int gNbNum = gridScenario.GetBaseStations().GetN ();

  // setup the nr simulation
  Ptr<NrPointToPointEpcHelper> epcHelper = CreateObject<NrPointToPointEpcHelper> ();
  Ptr<IdealBeamformingHelper> idealBeamformingHelper = CreateObject<IdealBeamformingHelper>();
  Ptr<NrHelper> nrHelper = CreateObject<NrHelper> ();

  nrHelper->SetBeamformingHelper(idealBeamformingHelper);
  nrHelper->SetEpcHelper (epcHelper);

  BandwidthPartInfoPtrVector allBwps;
  CcBwpCreator ccBwpCreator;

  OperationBandInfo band;

  /*
    * The BWP configuration of this example follows the scheme below. The values represent the maximum 
    * supported band of each BWP.
    *
    * The configured spectrum division 4 TDD is:
    * --------------------Band n40---------------|
    * --------------------CC0 TDD----------------|
    * ---BWP0---|---BWP1---|---BWP2---|---BWP3---|
    * ---10MHz--|---10MHz--|---10MHz--|---10MHz--|
    * 
    * The configured spectrum division 2 FDD is:
    * --------------------Band n40---------------|
    * --------------------CC0 TDD----------------|
    * -------BWP0----------|--------BWP1---------|
    * -------20MHz---------|--------20MHz--------|
    * 
    * The configured spectrum division 1 FDD is:
    * -------------------Band n40----------------|
    * -------------------CC0 TDD-----------------|
    * -------------------BWP0--------------------|
    * -------------------40MHz-------------------|
    *
    * The user can choose among any combination of different configurations. Ex: For UL, conf1, and for DL, conf 3.
    */
  std::unique_ptr<ComponentCarrierInfo> cc0 (new ComponentCarrierInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp0 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp1 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp2 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp3 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp4 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp5 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp6 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp7 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp8 (new BandwidthPartInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp9 (new BandwidthPartInfo ());

  // Create the configuration for band
  band.m_centralFrequency  = centralFrequencyBand;
  band.m_channelBandwidth = bandwidthBand;
  band.m_lowerFrequency = band.m_centralFrequency - band.m_channelBandwidth / 2;
  band.m_higherFrequency = band.m_centralFrequency + band.m_channelBandwidth / 2;

  // Component Carrier 0 for UL
  //double cc0Band = 100e6;
  cc0->m_ccId = 0;
  cc0->m_channelBandwidth = band.m_channelBandwidth;
  cc0->m_centralFrequency = band.m_centralFrequency;
  cc0->m_lowerFrequency = band.m_lowerFrequency;
  cc0->m_higherFrequency = band.m_higherFrequency;

  if (MabOn || QlOn || MabOnV2)
  {
    nBwps = 10;
    // BWP 0 
    double bwp0Band = BwpBand;
    bwp0->m_bwpId = bwpId;
    bwp0->m_centralFrequency = cc0->m_lowerFrequency + bwp0Band/2;
    bwp0->m_channelBandwidth = bwp0Band;
    bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
    bwp0->m_higherFrequency = cc0->m_lowerFrequency + bwp0Band;
    bwp0->m_scenario = m_deployScenario;
    bwpId++;

    // 2 Partition
    // BWP 1 
    double bwp2Band = BwpBand/2;
    bwp1->m_bwpId = bwpId;
    bwp1->m_centralFrequency = cc0->m_lowerFrequency + bwp2Band/2;
    bwp1->m_channelBandwidth = bwp2Band;
    bwp1->m_lowerFrequency = cc0->m_lowerFrequency;
    bwp1->m_higherFrequency = bwp0->m_centralFrequency;
    bwp1->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 2 
    bwp2->m_bwpId = bwpId;
    bwp2->m_centralFrequency =  bwp1->m_lowerFrequency + bwp2Band/2;
    bwp2->m_channelBandwidth = bwp2Band;
    bwp2->m_lowerFrequency = bwp1->m_higherFrequency;
    bwp2->m_higherFrequency = bwp1->m_higherFrequency + bwp2Band;
    bwp2->m_scenario = m_deployScenario;
    bwpId++;

    // 3 Partition
    // BWP 3
    double bwp3Band = BwpBand/3;
    bwp3->m_bwpId = bwpId;
    bwp3->m_centralFrequency = cc0->m_lowerFrequency + bwp3Band/2;
    bwp3->m_channelBandwidth = bwp3Band;
    bwp3->m_lowerFrequency = cc0->m_lowerFrequency;
    bwp3->m_higherFrequency = cc0->m_lowerFrequency + bwp3Band;
    bwp3->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 4 
    bwp4->m_bwpId = bwpId;
    bwp4->m_centralFrequency = bwp3->m_higherFrequency + bwp3Band/2;
    bwp4->m_channelBandwidth = bwp3Band;
    bwp4->m_lowerFrequency = bwp3->m_higherFrequency;
    bwp4->m_higherFrequency = bwp3->m_higherFrequency + bwp3Band;
    bwp4->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 5 
    bwp5->m_bwpId = bwpId;
    bwp5->m_centralFrequency =  bwp4->m_higherFrequency + bwp3Band/2;
    bwp5->m_channelBandwidth = bwp3Band;
    bwp5->m_lowerFrequency = bwp4->m_higherFrequency;
    bwp5->m_higherFrequency = bwp4->m_higherFrequency + bwp3Band;
    bwp5->m_scenario = m_deployScenario;
    bwpId++;

    // 4 Partition
    double bwp4Band = BwpBand/4;
    // BWP 6 
    bwp6->m_bwpId = bwpId;
    bwp6->m_centralFrequency =  cc0->m_lowerFrequency + bwp4Band/2;
    bwp6->m_channelBandwidth = bwp4Band;
    bwp6->m_lowerFrequency = cc0->m_lowerFrequency;
    bwp6->m_higherFrequency = cc0->m_lowerFrequency + bwp4Band;
    bwp6->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 7 
    bwp7->m_bwpId = bwpId;
    bwp7->m_centralFrequency =  bwp6->m_higherFrequency + bwp4Band/2;
    bwp7->m_channelBandwidth = bwp4Band;
    bwp7->m_lowerFrequency = bwp6->m_higherFrequency;
    bwp7->m_higherFrequency = bwp6->m_higherFrequency + bwp4Band;
    bwp7->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 8 
    bwp8->m_bwpId = bwpId;
    bwp8->m_centralFrequency =  bwp7->m_higherFrequency + bwp4Band/2;
    bwp8->m_channelBandwidth = bwp4Band;
    bwp8->m_lowerFrequency = bwp7->m_higherFrequency;
    bwp8->m_higherFrequency = bwp7->m_higherFrequency + bwp4Band;
    bwp8->m_scenario = m_deployScenario;
    bwpId++;

    // BWP 9 
    bwp9->m_bwpId = bwpId;
    bwp9->m_centralFrequency =  bwp8->m_lowerFrequency + bwp4Band/2;
    bwp9->m_channelBandwidth = bwp4Band;
    bwp9->m_lowerFrequency = bwp8->m_higherFrequency;
    bwp9->m_higherFrequency = bwp8->m_higherFrequency + bwp4Band;
    bwp9->m_scenario = m_deployScenario;
    bwpId++;
    
    cc0->AddBwp (std::move(bwp0));
    cc0->AddBwp (std::move(bwp1));
    cc0->AddBwp (std::move(bwp2));
    cc0->AddBwp (std::move(bwp3));
    cc0->AddBwp (std::move(bwp4));
    cc0->AddBwp (std::move(bwp5));
    cc0->AddBwp (std::move(bwp6));
    cc0->AddBwp (std::move(bwp7));
    cc0->AddBwp (std::move(bwp8));
    cc0->AddBwp (std::move(bwp9));
    band.AddCc (std::move(cc0));

  } else
  {

    if(BwpConfiguration == 4)
    {
      //NS_ABORT_IF (BwpBand > 10e6);
      SwitchBwpIds = "0|1|2|3|";
      nBwps = 4;
      // BWP 0 
      double bwp0Band = BwpBand;
      bwp0->m_bwpId = bwpId;
      bwp0->m_channelBandwidth = bwp0Band;
      bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
      bwp0->m_centralFrequency = cc0->m_lowerFrequency + bwp0Band/2;
      bwp0->m_higherFrequency = bwp0->m_centralFrequency + bwp0Band/2;
      bwp0->m_scenario = m_deployScenario;
      bwpId++;

      // BWP 1 
      double bwp1Band = BwpBand;
      bwp1->m_bwpId = bwpId;
      bwp1->m_channelBandwidth = bwp1Band;
      bwp1->m_lowerFrequency = bwp0->m_higherFrequency;
      bwp1->m_centralFrequency =  bwp1->m_lowerFrequency + bwp1Band/2;
      bwp1->m_higherFrequency = bwp1->m_lowerFrequency + bwp1Band;
      bwp1->m_scenario = m_deployScenario;
      bwpId++;
      
      // BWP 2 
      double bwp2Band = BwpBand;
      bwp2->m_bwpId = bwpId;
      bwp2->m_channelBandwidth = bwp2Band;
      bwp2->m_lowerFrequency = bwp1->m_higherFrequency;
      bwp2->m_centralFrequency = bwp2->m_lowerFrequency + bwp2Band/2;
      bwp2->m_higherFrequency = bwp2->m_lowerFrequency + bwp2Band;
      bwp2->m_scenario = m_deployScenario;      
      bwpId++;

      // BWP 3 UL  
      double bwp3Band = BwpBand;
      bwp3->m_bwpId = bwpId;
      bwp3->m_channelBandwidth = bwp3Band;
      bwp3->m_lowerFrequency = bwp2->m_higherFrequency;
      bwp3->m_centralFrequency =  bwp3->m_lowerFrequency + bwp3Band/2;
      bwp3->m_higherFrequency = bwp3->m_lowerFrequency + bwp3Band;
      bwp3->m_scenario = m_deployScenario;
      bwpId++;

      cc0->AddBwp (std::move(bwp0));
      cc0->AddBwp (std::move(bwp1));
      cc0->AddBwp (std::move(bwp2));
      cc0->AddBwp (std::move(bwp3));
      band.AddCc (std::move(cc0));

    }
    else if(BwpConfiguration == 3)
    {
      //NS_ABORT_IF (BwpBand > 10e6);
      SwitchBwpIds = "0|1|2|";
      nBwps = 3;
      // BWP 0 
      double bwp0Band = BwpBand;
      bwp0->m_bwpId = bwpId;
      bwp0->m_channelBandwidth = bwp0Band;
      bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
      bwp0->m_centralFrequency = cc0->m_lowerFrequency + bwp0Band/2;
      bwp0->m_higherFrequency = bwp0->m_centralFrequency + bwp0Band/2;
      bwp0->m_scenario = m_deployScenario;
      bwpId++;

      // BWP 1 
      double bwp1Band = BwpBand;
      bwp1->m_bwpId = bwpId;
      bwp1->m_channelBandwidth = bwp1Band;
      bwp1->m_lowerFrequency = bwp0->m_higherFrequency;
      bwp1->m_centralFrequency =  bwp1->m_lowerFrequency + bwp1Band/2;
      bwp1->m_higherFrequency = bwp1->m_lowerFrequency + bwp1Band;
      bwp1->m_scenario = m_deployScenario;
      bwpId++;
      
      // BWP 2 
      double bwp2Band = BwpBand;
      bwp2->m_bwpId = bwpId;
      bwp2->m_channelBandwidth = bwp2Band;
      bwp2->m_lowerFrequency = bwp1->m_higherFrequency;
      bwp2->m_centralFrequency = bwp2->m_lowerFrequency + bwp2Band/2;
      bwp2->m_higherFrequency = bwp2->m_lowerFrequency + bwp2Band;
      bwp2->m_scenario = m_deployScenario;        

      cc0->AddBwp (std::move(bwp0));
      cc0->AddBwp (std::move(bwp1));
      cc0->AddBwp (std::move(bwp2));
      band.AddCc (std::move(cc0));

    }
    else if(BwpConfiguration == 2)
    {
      //NS_ABORT_IF (BwpBand > 20e6);
      SwitchBwpIds = "0|1|";
      nBwps = 2;
      // BWP 0 
      double bwp0Band = BwpBand;
      bwp0->m_bwpId = bwpId;
      bwp0->m_channelBandwidth = bwp0Band;
      bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
      bwp0->m_centralFrequency = cc0->m_lowerFrequency + bwp0Band/2;
      bwp0->m_higherFrequency = bwp0->m_centralFrequency + bwp0Band/2;
      bwp0->m_scenario = m_deployScenario;
      bwpId++;

      // BWP 1 
      double bwp1Band = BwpBand;
      bwp1->m_bwpId = bwpId;
      bwp1->m_channelBandwidth = bwp1Band;
      bwp1->m_lowerFrequency = bwp0->m_higherFrequency;
      bwp1->m_centralFrequency =  bwp1->m_lowerFrequency + bwp1Band/2;
      bwp1->m_higherFrequency = bwp1->m_lowerFrequency + bwp1Band;
      bwp1->m_scenario = m_deployScenario;

      cc0->AddBwp (std::move(bwp0));
      cc0->AddBwp (std::move(bwp1));
      band.AddCc (std::move(cc0));

    } else if(BwpConfiguration == 1)
    {
      //NS_ABORT_IF (BwpBand > 40e6);
      SwitchBwpIds = "0|";
      nBwps = 1;
      // BWP 0 DL
      //std::unique_ptr<BandwidthPartInfo> bwp0 (new BandwidthPartInfo ());
      double bwp0Band = BwpBand;
      bwp0->m_bwpId = bwpId;
      bwp0->m_centralFrequency = cc0->m_lowerFrequency + bwp0Band/2;
      bwp0->m_channelBandwidth = bwp0Band;
      bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
      bwp0->m_higherFrequency = cc0->m_lowerFrequency + bwp0Band;
      bwp0->m_scenario = m_deployScenario;

      cc0->AddBwp (std::move(bwp0));
      band.AddCc (std::move(cc0));
      
    }
  }


  // Suggestion from the https://groups.google.com/g/5g-lena-users/c/lMG1km6E8I8/m/HGWBOurvAgAJ by Katerina (CTTC) 
  //nrHelper->SetSchedulerAttribute("EnableSrsInUlSlots", BooleanValue (false));
  //nrHelper->SetSchedulerAttribute("EnableSrsInFSlots", BooleanValue (false));

  // Channel Model
  if (Shadowing)
  {
    nrHelper->SetPathlossAttribute ("ShadowingEnabled", BooleanValue (true));
    std::cout << "Shadowing true" << std::endl;

  }else
  {
    nrHelper->SetPathlossAttribute ("ShadowingEnabled", BooleanValue (false));
    std::cout << "Shadowing false" << std::endl;

  }

  if (ChannelUpdate)
  { 
    Config::SetDefault ("ns3::ThreeGppChannelModel::UpdatePeriod", TimeValue (MilliSeconds (100))); // Set channel update period, 0 stands for no update.
    std::cout << "Update Period true" << std::endl;

  } else 
  {
    Config::SetDefault ("ns3::ThreeGppChannelModel::UpdatePeriod", TimeValue (MilliSeconds (0))); // Set channel update period, 0 stands for no update.
    std::cout << "Update Period false" << std::endl;
  }

  nrHelper->SetSchedulerTypeId (TypeId::LookupByName ("ns3::NrMacSchedulerTdmaPF"));
  
   // Error Model: UE and GNB with same spectrum error model.
   nrHelper->SetUlErrorModel (errorModel);
   nrHelper->SetDlErrorModel (errorModel);

  if (useFixedMcs)
  {
    nrHelper->SetSchedulerAttribute ("FixedMcsDl", BooleanValue (true));
    nrHelper->SetSchedulerAttribute ("FixedMcsUl", BooleanValue (true));
    nrHelper->SetSchedulerAttribute ("StartingMcsDl", UintegerValue (0));
    nrHelper->SetSchedulerAttribute ("StartingMcsUl", UintegerValue (0));
  }

  if (AmcModel == "ErrorModel")
  {
    // Both DL and UL AMC will have the same model behind.
    nrHelper->SetGnbDlAmcAttribute ("AmcModel", EnumValue (NrAmc::ErrorModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel
    nrHelper->SetGnbUlAmcAttribute ("AmcModel", EnumValue (NrAmc::ErrorModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel
  } else
  {
 // Both DL and UL AMC will have the same model behind.
    nrHelper->SetGnbDlAmcAttribute ("AmcModel", EnumValue (NrAmc::ShannonModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel
    nrHelper->SetGnbUlAmcAttribute ("AmcModel", EnumValue (NrAmc::ShannonModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel
  }
   

  // Beamforming method
  idealBeamformingHelper->SetAttribute ("BeamformingMethod", TypeIdValue (CellScanQuasiOmniBeamforming::GetTypeId ()));
  idealBeamformingHelper->SetBeamformingAlgorithmAttribute ("BeamSearchAngleStep", DoubleValue (beamSearchAngleStep));

  nrHelper->InitializeOperationBand (&band);
  allBwps = CcBwpCreator::GetAllBwps ({band});

  //////////////// Scenario according to ITU-R M2412.0 //////////////////////////////////////////////////////////
  double x = pow (10, totalTxPower/10);
  double y = pow (10, totalUePower/10);

  // Antennas for all the UEs
  nrHelper->SetUeAntennaAttribute ("NumRows", UintegerValue (1));
  nrHelper->SetUeAntennaAttribute ("NumColumns", UintegerValue (1));
  nrHelper->SetUeAntennaAttribute ("AntennaElement", PointerValue (CreateObject<IsotropicAntennaModel> ()));
  //nrHelper->SetUeAntennaAttribute ("ElementGain", DoubleValue (0));

  // Antennas for all the gNbs
  //nrHelper->SetGnbAntennaAttribute ("BearingAngle", DoubleValue (0.523)); // value in rad; 3º = 0.052 rad
  nrHelper->SetGnbAntennaAttribute ("DowntiltAngle", DoubleValue (DowntiltAngleDegree*M_PI/180)); // MAX value in degree: 180º = pi rad
  nrHelper->SetGnbAntennaAttribute ("NumRows", UintegerValue (NumElementsAntennaGnb));
  nrHelper->SetGnbAntennaAttribute ("NumColumns", UintegerValue (NumElementsAntennaGnb));
  nrHelper->SetGnbAntennaAttribute ("AntennaElement", PointerValue (CreateObject<ThreeGppAntennaModel> ()));
  //nrHelper->SetGnbAntennaAttribute ("ElementGain", DoubleValue (8));

  if (RlOn)
  {
	  if(RlCentral)
	  {
		  if (MabOn)
		  {
			  nrHelper->SetGnbBwpManagerAlgorithmTypeId(BwpManagerAlgorithmRlCentral::GetTypeId());
			  nrHelper->SetUeBwpManagerAlgorithmTypeId(BwpManagerAlgorithmRlCentral::GetTypeId());
		  }else if(MabOnV2)
		  {
			  nrHelper->SetGnbBwpManagerAlgorithmTypeId(BwpManagerAlgorithmMabv2::GetTypeId());
			  nrHelper->SetUeBwpManagerAlgorithmTypeId(BwpManagerAlgorithmMabv2::GetTypeId());
		  }
	  }else
	  {
		  if (MabOn)
		  {
			  nrHelper->SetGnbBwpManagerAlgorithmTypeId(BwpManagerAlgorithmMab::GetTypeId());
			  nrHelper->SetUeBwpManagerAlgorithmTypeId(BwpManagerAlgorithmMab::GetTypeId());
		  }else if (QlOn)
		  {
			  nrHelper->SetGnbBwpManagerAlgorithmTypeId(BwpManagerAlgorithmQL::GetTypeId());
			  nrHelper->SetUeBwpManagerAlgorithmTypeId(BwpManagerAlgorithmQL::GetTypeId());
		  }
	  }
  }else
  {
	  nrHelper->SetGnbBwpManagerAlgorithmTypeId(BwpManagerAlgorithmStatic::GetTypeId());
	  nrHelper->SetUeBwpManagerAlgorithmTypeId(BwpManagerAlgorithmStatic::GetTypeId());
  }


  uint32_t bwpIdForMmtc0 = 0;
  uint32_t bwpIdForMmtc1 = 1;
  uint32_t bwpIdForMmtc2 = 2;
  uint32_t bwpIdForMmtc3 = 3;
  uint32_t bwpIdForMmtc4 = 4;
  uint32_t bwpIdForMmtc5 = 5;
  uint32_t bwpIdForMmtc6 = 6;
  uint32_t bwpIdForMmtc7 = 7;
  uint32_t bwpIdForMmtc8 = 8;
  uint32_t bwpIdForMmtc9 = 9;


  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING", UintegerValue (bwpIdForMmtc0));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING2", UintegerValue (bwpIdForMmtc1));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING3", UintegerValue (bwpIdForMmtc2));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING4", UintegerValue (bwpIdForMmtc3));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_LOW_LAT_EMBB", UintegerValue (bwpIdForMmtc4));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("GBR_CONV_VOICE", UintegerValue (bwpIdForMmtc5));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("GBR_CONV_VIDEO", UintegerValue (bwpIdForMmtc6));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("GBR_GAMING", UintegerValue (bwpIdForMmtc7));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("GBR_NON_CONV_VIDEO", UintegerValue (bwpIdForMmtc8));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_VOICE_VIDEO_GAMING", UintegerValue (bwpIdForMmtc9));

  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING", UintegerValue (bwpIdForMmtc0));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING2", UintegerValue (bwpIdForMmtc1));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING3", UintegerValue (bwpIdForMmtc2));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_NRT_METERING4", UintegerValue (bwpIdForMmtc3));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_LOW_LAT_EMBB", UintegerValue (bwpIdForMmtc4));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("GBR_CONV_VOICE", UintegerValue (bwpIdForMmtc5));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("GBR_CONV_VIDEO", UintegerValue (bwpIdForMmtc6));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("GBR_GAMING", UintegerValue (bwpIdForMmtc7));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("GBR_NON_CONV_VIDEO", UintegerValue (bwpIdForMmtc8));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_VOICE_VIDEO_GAMING", UintegerValue (bwpIdForMmtc9));


  //Install and get the pointers to the NetDevices
  NetDeviceContainer gnbNetDev = nrHelper->InstallGnbDevice (gridScenario.GetBaseStations (), allBwps);
  NetDeviceContainer ueNetDev = nrHelper->InstallUeDevice (gridScenario.GetUserTerminals (), allBwps);
  // Manually set the attribute of the netdevice (gnbNetDev.Get (0)) and bandwidth part (0), (1), ...

  std::vector<std::string> BwpSwitchIdsStr{};
  if (RlOn)
  {
	  // Creating lists of bwpids involved in the switch
    std::vector<int> ConfigBwp1{0};
    std::vector<int> ConfigBwp2{1,2};
    std::vector<int> ConfigBwp3{3,4,5};
    std::vector<int> ConfigBwp4{6,7,8,9};
    if (SwitchBwpIds == "1-4")
    {  
      for (uint8_t iConfigBwp4 =0; iConfigBwp4 < ConfigBwp4.size(); iConfigBwp4++)
      {
        std::string SwitchBwpIds = std::to_string(ConfigBwp1[0]) +  "|" + std::to_string(ConfigBwp4[iConfigBwp4]) + "|";
        BwpSwitchIdsStr.push_back (SwitchBwpIds);
      }
    }else
    {
      for (uint8_t iConfigBwp2 =0; iConfigBwp2 < ConfigBwp2.size(); iConfigBwp2++)
      {
        for (uint8_t iConfigBwp3 =0; iConfigBwp3 < ConfigBwp3.size(); iConfigBwp3++)
        {
          for (uint8_t iConfigBwp4 =0; iConfigBwp4 < ConfigBwp4.size(); iConfigBwp4++)
          {
            std::string SwitchBwpIds = std::to_string(ConfigBwp1[0]) + "|" + std::to_string(ConfigBwp2[iConfigBwp2])  + "|" + std::to_string(ConfigBwp3[iConfigBwp3]) + "|" + std::to_string(ConfigBwp4[iConfigBwp4]) + "|";
            BwpSwitchIdsStr.push_back (SwitchBwpIds);
          }
        }
      }
    } 
	
    if (RlCentral)
    {
    	if(MabOn)
    	{
    		for (int i=0; i < Na; i++)
    		{
				QMab.push_back(0);
				NMab.push_back(0);
				//trackAction.push_back(0);
			}
    		int iSwitchBwpIds =0;
    		UePreviousTimeRlWindow=0;
    		for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
    		{
				Ptr<NrUeNetDevice> nrUeDev = ueNetDev.Get (iuser)->GetObject <NrUeNetDevice> ();
				Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
				BwpUe->m_algorithm->SetAttribute("SwitchBwpIds",StringValue (BwpSwitchIdsStr[iSwitchBwpIds]));
				UeBwpIds.push_back(BwpSwitchIdsStr[iSwitchBwpIds]);
				if (iSwitchBwpIds == int(BwpSwitchIdsStr.size()-1))
				{
				  iSwitchBwpIds=0;
				}else
				{
				  iSwitchBwpIds+=1;
				}

				UePreviousTimeListRlWindow.push_back(0);
				UePreviousTimeListMetricWindow.push_back(0);
				ChosenBwpList.push_back(0);
				v_TotalEnergyConsumptionPerBwp.push_back(0);
				v_RxByte.push_back(0);
				v_RxDuration.push_back(0); //simulation starts after 0.4s
				v_RxTime.push_back(0.4);
				v_metric.push_back(0);
    		}

    	}else if(MabOnV2)
    	{
    		for (int i=0; i < Na; i++)
			{
				QMab.push_back(0);
				NMab.push_back(0);
				//trackAction.push_back(0);
			}
			UePreviousTimeRlWindow=0;
    		int iSwitchBwpIds =0;
    		for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
    		{
				Ptr<NrUeNetDevice> nrUeDev = ueNetDev.Get (iuser)->GetObject <NrUeNetDevice> ();
				Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
				BwpUe->m_algorithm->SetAttribute("Epsilon",DoubleValue(epsilon));
				BwpUe->m_algorithm->SetAttribute("Na",UintegerValue(Na));
				BwpUe->m_algorithm->SetAttribute("SwitchBwpIds",StringValue (BwpSwitchIdsStr[iSwitchBwpIds]));
				BwpUe->m_algorithm->Init();
				UeBwpIds.push_back(BwpSwitchIdsStr[iSwitchBwpIds]);

				if (iSwitchBwpIds == int(BwpSwitchIdsStr.size()-1))
				{
				  iSwitchBwpIds=0;
				}else
				{
				  iSwitchBwpIds+=1;
				}

				UePreviousTimeListRlWindow.push_back(0);
				UePreviousTimeListMetricWindow.push_back(0);
				ChosenBwpList.push_back(0);
				v_TotalEnergyConsumptionPerBwp.push_back(0);
				v_RxByte.push_back(0);
				v_RxDuration.push_back(0); //simulation starts after 0.4s
				v_RxTime.push_back(0.4);
				v_metric.push_back(0);
			  }

    	}

    }else
    {
    	if (MabOn) // Multi Armed Bandit
		{
		  int iSwitchBwpIds =0;
		  for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
		  {
			Ptr<NrUeNetDevice> nrUeDev = ueNetDev.Get (iuser)->GetObject <NrUeNetDevice> ();
			Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
			BwpUe->m_algorithm->SetAttribute("Epsilon",DoubleValue(epsilon));
			BwpUe->m_algorithm->SetAttribute("Na",UintegerValue(Na));
			BwpUe->m_algorithm->SetAttribute("SwitchBwpIds",StringValue (BwpSwitchIdsStr[iSwitchBwpIds]));
			BwpUe->m_algorithm->Init();

			if (iSwitchBwpIds == int(BwpSwitchIdsStr.size()-1))
			{
			  iSwitchBwpIds=0;
			}else
			{
			  iSwitchBwpIds+=1;
			}

			UePreviousTimeListRlWindow.push_back(0);
			UePreviousTimeListMetricWindow.push_back(0);
			ChosenBwpList.push_back(0);
			v_TotalEnergyConsumptionPerBwp.push_back(0);
			v_RxByte.push_back(0);
			v_RxDuration.push_back(0); //simulation starts after 0.4s
			v_RxTime.push_back(0.4);
			v_metric.push_back(0);
		  }
		}else if (QlOn)
		{
			int iSwitchBwpIds =0;
		  for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
		  {
			Ptr<NrUeNetDevice> nrUeDev = ueNetDev.Get (iuser)->GetObject <NrUeNetDevice> ();
			Ptr<BwpManagerUe> BwpUe = DynamicCast<BwpManagerUe> (nrUeDev ->GetBwpManager());
			BwpUe->m_algorithm->SetAttribute("Epsilon",DoubleValue(epsilon));
			BwpUe->m_algorithm->SetAttribute("Na",UintegerValue(Na));
			BwpUe->m_algorithm->SetAttribute("NStates",UintegerValue(4));
			BwpUe->m_algorithm->SetAttribute("SwitchBwpIds",StringValue (BwpSwitchIdsStr[iSwitchBwpIds]));
			BwpUe->m_algorithm->SetAttribute("State-Action",StringValue ("0|0.005|1|0.01|2|0.015|3|0.02|4|0.025|"));
			BwpUe->m_algorithm->Init();

			if (iSwitchBwpIds == int(BwpSwitchIdsStr.size()-1))
			{
			  iSwitchBwpIds=0;
			}else
			{
			  iSwitchBwpIds+=1;
			}
			UePreviousTimeListRlWindow.push_back(0);
			UePreviousTimeListMetricWindow.push_back(0);
			ChosenBwpList.push_back(0);
			v_TotalEnergyConsumptionPerBwp.push_back(0);
			v_RxByte.push_back(0);
			v_RxDuration.push_back(0); //simulation starts after 0.4s
			v_RxTime.push_back(0.4);
			v_metric.push_back(0);
			  }
		}
    }

  } else
  {
	  for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
	  {
		  UePreviousTimeListRlWindow.push_back(0);
		  UePreviousTimeListMetricWindow.push_back(0);
		  ChosenBwpList.push_back(0);
		  v_TotalEnergyConsumptionPerBwp.push_back(0);
		  v_RxByte.push_back(0);
		  v_RxDuration.push_back(0); //simulation starts after 0.4s
		  v_RxTime.push_back(0.4);
		  v_metric.push_back(0);
	  }
  }
  
  // Setting BWP
  double anglerad;
  for (uint32_t i = 0; i < gridScenario.GetBaseStations().GetN () ; ++i) // gNB
  {
    for (uint32_t iBwp=0;iBwp<nBwps;iBwp++) //BWP
    {
      // BWP
      nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp)->SetAttribute ("Numerology", UintegerValue (numerology));
      nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp)->SetAttribute ("TxPower",
        DoubleValue (10 * log10 ((band.GetBwpAt (0, iBwp)->m_channelBandwidth/bandwidthBand) * x)));
      nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp)->SetAttribute ("Pattern", StringValue (pattern));
      //std::cout << "Bwp: " << iBwp << ", Pt dBm: " << 10 * log10 ((band.GetBwpAt (0, iBwp)->m_channelBandwidth/bandwidthBand) * x) << std::endl;

      if (i % 3 == 0)
      {
        if (gridScenario.GetAntennaOrientationRadians (0)+BearingAngleTilt*M_PI/180 > M_PI)
        {
          anglerad = ((gridScenario.GetAntennaOrientationRadians (0)*180/M_PI +BearingAngleTilt) - 360)*M_PI/180;

        }else
        {
          anglerad = (gridScenario.GetAntennaOrientationRadians (0)+BearingAngleTilt*M_PI/180);
        } 
        Ptr<NrGnbPhy> phy0 = nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp);
        Ptr<UniformPlanarArray> antenna0 =
          ConstCast<UniformPlanarArray> (phy0->GetSpectrumPhy ()->GetAntennaArray ());
        antenna0->SetAttribute ("BearingAngle", DoubleValue (anglerad));
        //std::cout<<"anglerad 1:" << anglerad*180/M_PI << std::endl;
      }else if(i % 3 == 1)
      {
        if (gridScenario.GetAntennaOrientationRadians (1)+BearingAngleTilt*M_PI/180 > M_PI)
        {
          anglerad = ((gridScenario.GetAntennaOrientationRadians (1)*180/M_PI +BearingAngleTilt) - 360)*M_PI/180;

        }else
        {
          anglerad = (gridScenario.GetAntennaOrientationRadians (1)+BearingAngleTilt*M_PI/180);
        } 
        Ptr<NrGnbPhy> phy0 = nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp);
        Ptr<UniformPlanarArray> antenna0 =
          ConstCast<UniformPlanarArray> (phy0->GetSpectrumPhy ()->GetAntennaArray ());
        antenna0->SetAttribute ("BearingAngle", DoubleValue (anglerad));
        //std::cout<<"anglerad 2:" << anglerad*180/M_PI << std::endl;
      }else
      {
        if (gridScenario.GetAntennaOrientationRadians (2)+BearingAngleTilt*M_PI/180 > M_PI)
        {
          anglerad = ((gridScenario.GetAntennaOrientationRadians (2)*180/M_PI +BearingAngleTilt) - 360)*M_PI/180;

        }else
        {
          anglerad = (gridScenario.GetAntennaOrientationRadians (2)+BearingAngleTilt*M_PI/180);
        } 
        Ptr<NrGnbPhy> phy0 = nrHelper->GetGnbPhy (gnbNetDev.Get (i), iBwp);
        Ptr<UniformPlanarArray> antenna0 =
          ConstCast<UniformPlanarArray> (phy0->GetSpectrumPhy ()->GetAntennaArray ());
        antenna0->SetAttribute ("BearingAngle", DoubleValue (anglerad));
        //std::cout<<"anglerad 3:" << anglerad*180/M_PI << std::endl;
      }
    }
  }

  

  for (uint32_t i = 0; i < gridScenario.GetUserTerminals().GetN () ; ++i)
  {
	  for (uint32_t ibwpid = 0; ibwpid < nBwps; ++ibwpid)
	  {
		  nrHelper->GetUePhy (ueNetDev.Get (i), ibwpid)->SetAttribute ("TxPower", DoubleValue (10 * log10 (y)));
		  nrHelper->GetUePhy (ueNetDev.Get (i), ibwpid)->SetAttribute ("NoiseFigure", DoubleValue (7));
	  }
  }

  for (auto it = gnbNetDev.Begin (); it != gnbNetDev.End (); ++it)
    {
      DynamicCast<NrGnbNetDevice> (*it)->UpdateConfig ();
    }

  for (auto it = ueNetDev.Begin (); it != ueNetDev.End (); ++it)
    {
      DynamicCast<NrUeNetDevice> (*it)->UpdateConfig ();
    }
  ///////////////////////////////////////////////////////////////////////////////////////////////////////////

  // create the internet and install the IP stack on the UEs
  // get SGW/PGW and create a single RemoteHost
  Ptr<Node> pgw = epcHelper->GetPgwNode ();
  NodeContainer remoteHostContainer;
  remoteHostContainer.Create (1);
  Ptr<Node> remoteHost = remoteHostContainer.Get (0);
  InternetStackHelper internet;
  internet.Install (remoteHostContainer);

  // connect a remoteHost to pgw. Setup routing too
  PointToPointHelper p2ph;
  p2ph.SetDeviceAttribute ("DataRate", DataRateValue (DataRate ("100Gb/s")));
  p2ph.SetDeviceAttribute ("Mtu", UintegerValue (2500));
  p2ph.SetChannelAttribute ("Delay", TimeValue (Seconds (0.000)));
  NetDeviceContainer internetDevices = p2ph.Install (pgw, remoteHost);
  Ipv4AddressHelper ipv4h;
  Ipv4StaticRoutingHelper ipv4RoutingHelper;
  ipv4h.SetBase ("1.0.0.0", "255.0.0.0");
  Ipv4InterfaceContainer internetIpIfaces = ipv4h.Assign (internetDevices);
  Ptr<Ipv4StaticRouting> remoteHostStaticRouting = ipv4RoutingHelper.GetStaticRouting (remoteHost->GetObject<Ipv4> ());
  remoteHostStaticRouting->AddNetworkRouteTo (Ipv4Address ("7.0.0.0"), Ipv4Mask ("255.0.0.0"), 1);
  internet.Install (gridScenario.GetUserTerminals());
  Ipv4InterfaceContainer ueIpIface;
  ueIpIface = epcHelper->AssignUeIpv4Address (NetDeviceContainer (ueNetDev));

  Ipv4Address remoteHostAddr = internetIpIfaces.GetAddress (1);

  // Set the default gateway for the UEs
  for (uint32_t j = 0; j < gridScenario.GetUserTerminals().GetN (); ++j)
    {
      Ptr<Ipv4StaticRouting> ueStaticRouting =
      ipv4RoutingHelper.GetStaticRouting (gridScenario.GetUserTerminals().Get (j)->GetObject<Ipv4> ());
      ueStaticRouting->SetDefaultRoute (epcHelper->GetUeDefaultGatewayAddress (), 1);
      //ChosenBwpList.push_back(0);
    }

  // attach UEs to the closest eNB before creating the dedicated flows
  nrHelper->AttachToClosestEnb (ueNetDev, gnbNetDev);



  //Energy Model 

  // Energy Framework
  BasicEnergySourceHelper basicSourceHelper;
  basicSourceHelper.Set ("BasicEnergySourceInitialEnergyJ", DoubleValue (1000000));
  basicSourceHelper.Set ("BasicEnergySupplyVoltageV", DoubleValue (1.0));
  // Install Energy Source
  EnergySourceContainer sources = basicSourceHelper.Install (gridScenario.GetUserTerminals ());
  EnergySourceContainer Enb_sources = basicSourceHelper.Install (gridScenario.GetBaseStations());
  // Device Energy Model
  NrRadioEnergyModelHelper nrEnergyHelper;
  NrRadioEnergyModelEnbHelper enbEnergyHelper;
  DeviceEnergyModelContainer deviceEnergyModel;
  //TODO: correct conditions
  if (RlOn)
  {
    int iSwitchBwpIds =0;
    for (uint32_t iuser =0; iuser < gridScenario.GetUserTerminals().GetN (); iuser++)
    {
      nrEnergyHelper.SetBwpIds(BwpSwitchIdsStr[iSwitchBwpIds]);

      if (iSwitchBwpIds == int(BwpSwitchIdsStr.size())-1)
      {
        iSwitchBwpIds=0;
      }else
      {
        iSwitchBwpIds+=1;
      }
      
      Ptr<DeviceEnergyModel> model = nrEnergyHelper.DoInstall(ueNetDev.Get(iuser), sources.Get(iuser));
      deviceEnergyModel.Add (model);
    }
  }else
  {
    nrEnergyHelper.SetBwpIds(SwitchBwpIds);
    deviceEnergyModel = nrEnergyHelper.Install (ueNetDev, sources);
  }

   if (UlMode)
  {
	  for (uint32_t iDeviceEnergyModel = 0; iDeviceEnergyModel < deviceEnergyModel.GetN();iDeviceEnergyModel++)
	   {
		  deviceEnergyModel.Get(iDeviceEnergyModel)->SetAttribute("SleepA",DoubleValue (0.045)); // IDLE
      deviceEnergyModel.Get(iDeviceEnergyModel)->SetAttribute("RxCurrentA",DoubleValue (0.300)); // RX_DATA
      deviceEnergyModel.Get(iDeviceEnergyModel)->SetAttribute("RxCTRLCurrentA",DoubleValue (0.100)); // RX_CTRL
      deviceEnergyModel.Get(iDeviceEnergyModel)->SetAttribute("TxCurrentA",DoubleValue (0.700)); // TX
	   }
  }

  //nrEnergyHelper.SetBwpIds(SwitchBwpIds);
  //DeviceEnergyModelContainer deviceEnergyModel = nrEnergyHelper.Install (ueNetDev, sources);
  DeviceEnergyModelContainer bsEnergyModel = enbEnergyHelper.Install (gnbNetDev, Enb_sources);

 /////////////////////////

  // install UDP applications
  uint16_t dlPort = 1234;
  uint16_t ulPort = dlPort + gNbNum * ueNumScenario + 1;
  ApplicationContainer clientApps, clientApps2ndHalf, serverApps;

  for (uint32_t u = 0; u < gridScenario.GetUserTerminals().GetN(); ++u)
  {
    if (UlMode)  
    {
      if (RlOn)
      {
        if (TrafficModel == "RegularReport") // UL traffic
        {
          PacketSinkHelper ulPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (Ipv4Address::GetAny (), ulPort));
          serverApps.Add (ulPacketSinkHelper.Install (remoteHost));

          UdpClientHelper ulClient (remoteHostAddr, ulPort);
          ulClient.SetAttribute("PacketSize", UintegerValue(PacketSize));
          ulClient.SetAttribute ("Interval", TimeValue (Seconds(1.0/lambdaUll)));
          ulClient.SetAttribute ("MaxPackets", UintegerValue(0xFFFFFFFF));
          clientApps.Add (ulClient.Install (gridScenario.GetUserTerminals().Get(u)));

          Ptr<EpcTft> tft = Create<EpcTft> ();
          EpcTft::PacketFilter ulpf;
          ulpf.remotePortStart = ulPort;
          ulpf.remotePortEnd = ulPort;
          ++ulPort;
          
          enum EpsBearer::Qci q;
          q = EpsBearer::NGBR_NRT_METERING;
          EpsBearer bearer (q);
          tft->Add (ulpf);
          
          nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
        } else if (TrafficModel == "TriggeredReport")
        {
          //PacketSinkHelper ulPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (remoteHostAddr, ulPort));
          PacketSinkHelper ulPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (Ipv4Address::GetAny (), ulPort));
          serverApps.Add (ulPacketSinkHelper.Install (remoteHost));

          /*
          UdpPoissonClientHelper poissonUl (remoteHostAddr, ulPort);
          poissonUl.SetAttribute("PacketSize", UintegerValue(PacketSize));
          poissonUl.SetAttribute ("Interval", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
          poissonUl.SetAttribute ("MaxPackets", UintegerValue(0xFFFFFFFF));
          clientApps.Add (poissonUl.Install (gridScenario.GetUserTerminals().Get(u)));
          */

          OnOffHelper onoffUl ("ns3::UdpSocketFactory", InetSocketAddress (remoteHostAddr, ulPort));
          onoffUl.SetConstantRate(DataRate ("500kbps"),PacketSize);
          onoffUl.SetAttribute ("OnTime", StringValue ("ns3::ConstantRandomVariable[Constant=0.001]"));
          onoffUl.SetAttribute ("OffTime", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
          onoffUl.SetAttribute ("PacketSize", UintegerValue(PacketSize));
          onoffUl.SetAttribute ("StartTime", TimeValue (Seconds (0.4)));
          onoffUl.SetAttribute ("StopTime", TimeValue (Seconds (simTime)));
          clientApps.Add (onoffUl.Install (gridScenario.GetUserTerminals().Get(u)));
          
          Ptr<EpcTft> tft = Create<EpcTft> ();
          EpcTft::PacketFilter ulpf;
          ulpf.remotePortStart = ulPort;
          ulpf.remotePortEnd = ulPort;
          ++ulPort;
          tft->Add (ulpf);
          
          enum EpsBearer::Qci q;
          q = EpsBearer::NGBR_NRT_METERING;
          EpsBearer bearer (q);
          nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
        }

      }else
      {
        if (TrafficModel == "RegularReport") // UL traffic
        {
          PacketSinkHelper ulPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (Ipv4Address::GetAny (), ulPort));
          serverApps.Add (ulPacketSinkHelper.Install (remoteHost));

          UdpClientHelper ulClient (remoteHostAddr, ulPort);
          ulClient.SetAttribute("PacketSize", UintegerValue(PacketSize));
          ulClient.SetAttribute ("Interval", TimeValue (Seconds(1.0/lambdaUll)));
          ulClient.SetAttribute ("MaxPackets", UintegerValue(0xFFFFFFFF));
          clientApps.Add (ulClient.Install (gridScenario.GetUserTerminals().Get(u)));

          Ptr<EpcTft> tft = Create<EpcTft> ();
          EpcTft::PacketFilter ulpf;
          ulpf.remotePortStart = ulPort;
          ulpf.remotePortEnd = ulPort;
          ++ulPort;
        
          enum EpsBearer::Qci q;
          if (BwpConfiguration == 4)
          {
            if (u < ueNumScenario*0.25)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else if (u >= ueNumScenario*0.25 && u < ueNumScenario*0.5)
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            else if (u >= ueNumScenario*0.5 && u < ueNumScenario*0.75)
            {
              q = EpsBearer::NGBR_NRT_METERING3;
            }
            else
            {
              q = EpsBearer::NGBR_NRT_METERING4;
            }
            EpsBearer bearer (q);
            tft->Add (ulpf);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          }else if (BwpConfiguration == 3)
          {
            if (u < ueNumScenario*0.33)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else if(u >= ueNumScenario*0.33 && u < ueNumScenario*0.66)
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            else
            {
              q = EpsBearer::NGBR_NRT_METERING3;
            }
            EpsBearer bearer (q);
            tft->Add (ulpf);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);

          } 
          else if (BwpConfiguration == 2)
          {
            if (u < ueNumScenario*0.5)
            //if (u <= 1)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            EpsBearer bearer (q);
            tft->Add (ulpf);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          } else if (BwpConfiguration == 1)
          {
            q = EpsBearer::NGBR_NRT_METERING;

            EpsBearer bearer (q);
            tft->Add (ulpf);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          }
        } else if (TrafficModel == "TriggeredReport")
        {
          PacketSinkHelper ulPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (remoteHostAddr, ulPort));
          serverApps.Add (ulPacketSinkHelper.Install (remoteHost));

          /*
          UdpPoissonClientHelper poissonUl (remoteHostAddr, ulPort);
          poissonUl.SetAttribute("PacketSize", UintegerValue(PacketSize));
          poissonUl.SetAttribute ("Interval", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
          poissonUl.SetAttribute ("MaxPackets", UintegerValue(0xFFFFFFFF));
          clientApps.Add (poissonUl.Install (gridScenario.GetUserTerminals().Get(u)));
          */
          OnOffHelper onoffUl ("ns3::UdpSocketFactory", InetSocketAddress (remoteHostAddr, ulPort));
           onoffUl.SetConstantRate(DataRate ("500kbps"),PacketSize);
          //onoffUl.SetAttribute ("DataRate", DataRate ("1MBps"));
          onoffUl.SetAttribute ("OnTime", StringValue ("ns3::ConstantRandomVariable[Constant=0.001]"));
          onoffUl.SetAttribute ("OffTime", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
          onoffUl.SetAttribute ("PacketSize", UintegerValue(PacketSize));
          onoffUl.SetAttribute ("StartTime", TimeValue (Seconds (0.4)));
          onoffUl.SetAttribute ("StopTime", TimeValue (Seconds (simTime)));


          clientApps.Add (onoffUl.Install (gridScenario.GetUserTerminals().Get(u)));
          
          Ptr<EpcTft> tft = Create<EpcTft> ();
          EpcTft::PacketFilter ulpf;
          ulpf.remotePortStart = ulPort;
          ulpf.remotePortEnd = ulPort;
          ++ulPort;
          tft->Add (ulpf);
          
          enum EpsBearer::Qci q;
          if (BwpConfiguration == 4)
          {
            if (u < ueNumScenario*0.25)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else if (u >= ueNumScenario*0.25 && u < ueNumScenario*0.5)
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            else if (u >= ueNumScenario*0.5 && u < ueNumScenario*0.75)
            {
              q = EpsBearer::NGBR_NRT_METERING3;
            }
            else if (u >= ueNumScenario*0.75)
            {
              q = EpsBearer::NGBR_NRT_METERING4;
            }
            EpsBearer bearer (q);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          }else if (BwpConfiguration == 3)
          {
            if (u <= ueNumScenario*0.33)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else if(u > ueNumScenario*0.33 && u <= ueNumScenario*0.66)
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            else
            {
              q = EpsBearer::NGBR_NRT_METERING3;
            }
            EpsBearer bearer (q);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);

          }else if (BwpConfiguration == 2)
          {
            if (u < ueNumScenario*0.5)
            //if (u <= 1)
            {
              q = EpsBearer::NGBR_NRT_METERING;
            }
            else
            {
              q = EpsBearer::NGBR_NRT_METERING2;
            }
            EpsBearer bearer (q);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          } else if (BwpConfiguration == 1)
          {
            q = EpsBearer::NGBR_NRT_METERING;

            EpsBearer bearer (q);
            nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
          }
        }
      }
      
    }else
    {
      /////////////////////DL TRAFFIC////////////////////////////////////
      
      PacketSinkHelper dlPacketSinkHelper ("ns3::UdpSocketFactory", InetSocketAddress (ueIpIface.GetAddress(u), dlPort));
      serverApps.Add (dlPacketSinkHelper.Install (gridScenario.GetUserTerminals().Get (u)));

      OnOffHelper onoff ("ns3::UdpSocketFactory", InetSocketAddress (ueIpIface.GetAddress(u), dlPort));
      onoff.SetAttribute ("OnTime", StringValue ("ns3::ConstantRandomVariable[Constant=0.001]"));
      onoff.SetAttribute ("OffTime", StringValue ("ns3::ExponentialRandomVariable[Mean="+Lambda+"]"));
      onoff.SetAttribute ("PacketSize", UintegerValue(PacketSize));
      onoff.SetAttribute ("StartTime", TimeValue (Seconds (0.5)));
      onoff.SetAttribute ("StopTime", TimeValue (Seconds (simTime)));
      clientApps.Add (onoff.Install (remoteHost));


      Ptr<EpcTft> tft = Create<EpcTft> ();
      EpcTft::PacketFilter dlpf;
      dlpf.localPortStart = dlPort;
      dlpf.localPortEnd = dlPort;
      ++dlPort;

      enum EpsBearer::Qci q;
      if (BwpConfiguration == 4)
      {
        if (u <= ueNumScenario*0.25)
        {
          q = EpsBearer::NGBR_NRT_METERING;
        }
        else if (u > ueNumScenario*0.25 && u <= ueNumScenario*0.5)
        {
          q = EpsBearer::NGBR_NRT_METERING2;
        }
        else if (u > ueNumScenario*0.5 && u <= ueNumScenario*0.75)
        {
          q = EpsBearer::NGBR_NRT_METERING3;
        }
        else if (u > ueNumScenario*0.75)
        {
          q = EpsBearer::NGBR_NRT_METERING4;
        }
        EpsBearer bearer (q);
        tft->Add (dlpf);
        nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
      }else if (BwpConfiguration == 3)
      {
        if (u <= ueNumScenario*0.33)
        {
          q = EpsBearer::NGBR_NRT_METERING;
        }
        else if(u > ueNumScenario*0.33 && u <= ueNumScenario*0.66)
        {
          q = EpsBearer::NGBR_NRT_METERING2;
        }
        else
        {
          q = EpsBearer::NGBR_NRT_METERING3;
        }
        EpsBearer bearer (q);
        tft->Add (dlpf);
        nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);

      }else if (BwpConfiguration == 2)
      {
        if (u <= ueNumScenario*0.5)
        {
          q = EpsBearer::NGBR_NRT_METERING;
        }
        else
        {
          q = EpsBearer::NGBR_NRT_METERING2;
        }
        EpsBearer bearer (q);
        tft->Add (dlpf);
        nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
      } else if (BwpConfiguration == 1)
      {
        q = EpsBearer::NGBR_NRT_METERING;

        EpsBearer bearer (q);
        tft->Add (dlpf);
        nrHelper->ActivateDedicatedEpsBearer(ueNetDev.Get(u), bearer, tft);
      }
    
    }
  
  }
  

  if (RandomDataRate)
  {
	  double iSimTime = 0;
	  while(iSimTime < simTime)
	  {
		iSimTime += Interval2ChangeRate;
		//std::cout << "iSimTime: " << iSimTime << std::endl;
		Simulator::Schedule (Seconds(iSimTime), &DataRateChange,&clientApps,gridScenario.GetUserTerminals().GetN(),TxOffered,"|");

	  }
  }

  // start UDP server and client apps
  serverApps.Start (Seconds (udpAppStartTime));
  clientApps.Start (Seconds (udpAppStartTime));
  //clientApps2ndHalf.Start (Seconds (simTime/2));
  
  serverApps.Stop (Seconds (simTime));
  clientApps.Stop (Seconds (simTime));
  //clientApps2ndHalf.Stop (Seconds (simTime));

  // enable the traces provided by the nr module
  nrHelper->EnableTraces();

  if (UlMode)
  {
    std::ostringstream oss;
    oss << "/NodeList/"
        << gridScenario.GetUserTerminals().Get (0)->GetId ()
      << "/ApplicationList/0"
      << "/$ns3::OnOffApplication/Tx";

    Config::Connect (oss.str (), MakeCallback (&TraceSentPacket));

  }

  m_ipv4 = remoteHost->GetObject<Ipv4L3Protocol> ();
  //m_ipv4->TraceConnectWithoutContext ("LocalDeliver", MakeBoundCallback (&TraceRxIpv4Packet,window,simTime,ueNetDev.Get(0),ueIpIface.Get(0)));
  m_ipv4->TraceConnectWithoutContext ("LocalDeliver", MakeBoundCallback (&TraceRxIpv4Packet,gNbNum,&ueNetDev,&ueIpIface));


 for (uint32_t i = 0; i < ueNetDev.GetN (); i++)
  {
    Ptr<NrSpectrumPhy > ue1SpectrumPhy = DynamicCast<NrUeNetDevice>
        (ueNetDev.Get (i))->GetPhy (0)->GetSpectrumPhy ();
    //ue1SpectrumPhy->TraceConnectWithoutContext ("RxPacketTraceUe", MakeBoundCallback (&UeReceptionTrace, this));
    Ptr<NrInterference> ue1SpectrumPhyInterference = ue1SpectrumPhy->GetNrInterference ();
    NS_ABORT_IF (!ue1SpectrumPhyInterference);
    ue1SpectrumPhyInterference->TraceConnectWithoutContext ("SnrPerProcessedChunk", MakeBoundCallback (&UeSnrPerProcessedChunk,&ueNetDev,&nrHelper, i));
    //ue1SpectrumPhyInterference->TraceConnectWithoutContext ("RssiPerProcessedChunk", MakeCallback (&UeRssiPerProcessedChunk));
  }

  FlowMonitorHelper flowmonHelper;
  NodeContainer endpointNodes;
  endpointNodes.Add (remoteHost);
  endpointNodes.Add (gridScenario.GetUserTerminals());

  Ptr<ns3::FlowMonitor> monitor = flowmonHelper.Install (endpointNodes);
  monitor->SetAttribute ("DelayBinWidth", DoubleValue (0.001));
  monitor->SetAttribute ("JitterBinWidth", DoubleValue (0.001));
  monitor->SetAttribute ("PacketSizeBinWidth", DoubleValue (20));


  if (RlOn)
  {
	  if (RlCentral)
	  {
		  for (uint32_t i = 0; i < ueNetDev.GetN (); i++)
		  {
			  deviceEnergyModel.Get(i)->TraceConnectWithoutContext ("TotalEnergyConsumptionTrace", MakeBoundCallback (&UeEnergyConsumptionUpdateRlCentral,&ueNetDev,monitor,i));

		  }

	  }else
	  {
		  for (uint32_t i = 0; i < ueNetDev.GetN (); i++)
		  {
			  deviceEnergyModel.Get(i)->TraceConnectWithoutContext ("TotalEnergyConsumptionTrace", MakeBoundCallback (&UeEnergyConsumptionUpdateRl,&ueNetDev,monitor,i));

		  }
		  for (uint32_t j = 0; j < gnbNetDev.GetN (); j++)
		  {
			  bsEnergyModel.Get(j)->TraceConnectWithoutContext ("TotalEnergyConsumptionTrace", MakeBoundCallback (&GnbEnergyConsumptionUpdate,&nrHelper,&gnbNetDev, j));

		  }
	  }


  }else
  {
	  for (uint32_t i = 0; i < ueNetDev.GetN (); i++)
	  {
		  deviceEnergyModel.Get(i)->TraceConnectWithoutContext ("TotalEnergyConsumptionTrace", MakeBoundCallback (&UeEnergyConsumptionUpdateRl,&ueNetDev,monitor,i));

	  }
	  for (uint32_t j = 0; j < gnbNetDev.GetN (); j++)
	  {
		  bsEnergyModel.Get(j)->TraceConnectWithoutContext ("TotalEnergyConsumptionTrace", MakeBoundCallback (&GnbEnergyConsumptionUpdate,&nrHelper,&gnbNetDev, j));

	  }
  }



  AsciiTraceHelper asciiTraceHelper;
  Ptr<NrRadioEnvironmentMapHelper> remHelper = CreateObject<NrRadioEnvironmentMapHelper> ();

  if (RemMode){

      // REM Generation
    double xMin;
    double xMax;
    uint16_t xRes;
    double yMin;
    double yMax;
    uint16_t yRes;
    double z;
    std::string simTagRemBwp;
    //Rem parameters
    
    if(Isd == 1000){ 
      xMin = -2000.0;
      xMax = 2000.0;
      xRes = 200;
      yMin = -2000.0;
      yMax = 2000.0;
      yRes = 200;
      z = 30;
      simTagRemBwp = simTag + "_bwp_" + std::to_string(remBwpId);
    }else if(Isd == 500)
    {
      xMin = -750.0;
      xMax = 750.0;
      xRes = 200;
      yMin = -750.0;
      yMax = 750.0;
      yRes = 200;
      z = 30;
      simTagRemBwp = simTag + "_bwp_" + std::to_string(remBwpId);
    }else if (Isd == 200)
    {
      xMin = -400.0;
      xMax = 400.0;
      xRes = 200;
      yMin = -400.0;
      yMax = 400.0;
      yRes = 200;
      z = 30;
      simTagRemBwp = simTag + "_bwp_" + std::to_string(remBwpId);

    }else if(Isd == 100){

    xMin = -40.0;
      xMax = 80.0;
      xRes = 50;
      yMin = -70.0;
      yMax = 50.0;
      yRes = 50;
      z = 1.5;
      simTagRemBwp = simTag + "_bwp_" + std::to_string(remBwpId);
    }else
    {
      xMin = -4000.0;
      xMax = 4000.0;
      xRes = 200;
      yMin = -4000.0;
      yMax = 4000.0;
      yRes = 200;
      z = 30;
      simTagRemBwp = simTag + "_bwp_" + std::to_string(remBwpId);
    }
      //gnbNetDev.Get (0)->GetObject<NrGnbNetDevice> ()->GetPhy (remBwpId)->GetBeamManager ()->ChangeBeamformingVector (ueNetDev.Get (0));
    if (UlMode)
    {
      //Radio Environment Map Generation for ccId 0
      
      remHelper->SetMinX (xMin);
      remHelper->SetMaxX (xMax);
      remHelper->SetResX (xRes);
      remHelper->SetMinY (yMin);
      remHelper->SetMaxY (yMax);
      remHelper->SetResY (yRes);
      remHelper->SetZ (z);
      remHelper->SetSimTag (simTagRemBwp);
      remHelper->SetNumOfItToAverage(1);

      remHelper->SetRemMode (NrRadioEnvironmentMapHelper::UE_COVERAGE);
      remHelper->CreateRem (ueNetDev, gnbNetDev.Get (1), remBwpId);
      //remHelper->CreateRem (ueNetDev.Get(1),gnbNetDev.Get(1),remBwpId);
      //remHelper->CreateRem (ueNetDev.Get(2),gnbNetDev.Get(2),remBwpId);

    }else
    {
      //Radio Environment Map Generation for ccId 0
      remHelper->SetMinX (xMin);
      remHelper->SetMaxX (xMax);
      remHelper->SetResX (xRes);
      remHelper->SetMinY (yMin);
      remHelper->SetMaxY (yMax);
      remHelper->SetResY (yRes);
      remHelper->SetZ (z);
      remHelper->SetSimTag (simTagRemBwp);
      remHelper->SetNumOfItToAverage(1);

      remHelper->SetRemMode (NrRadioEnvironmentMapHelper::COVERAGE_AREA);
      remHelper->CreateRem (gnbNetDev, ueNetDev.Get(0),remBwpId);

    }
  }

  Simulator::Stop (Seconds (simTime+0.4));
  Simulator::Run ();

  /*
   * To check what was installed in the memory, i.e., BWPs of eNb Device, and its configuration.
   * Example is: Node 1 -> Device 0 -> BandwidthPartMap -> {0,1} BWPs -> NrGnbPhy -> NrPhyMacCommong-> Numerology, Bandwidth, ...
  GtkConfigStore config;
  config.ConfigureAttributes ();
  */

  // Print per-flow statistics
  monitor->CheckForLostPackets ();
  Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier> (flowmonHelper.GetClassifier ());
  FlowMonitor::FlowStatsContainer stats = monitor->GetFlowStats ();

  double averageFlowThroughput = 0.0;
  double averageFlowDelay = 0.0;
  double statDurationTX = 0;
  double statDurationRX = 0;

  for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator i = stats.begin (); i != stats.end (); ++i)
    {
      Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow (i->first);
      std::stringstream protoStream;
      protoStream << (uint16_t) t.protocol;

      // some metrics calculation
	    statDurationRX = i->second.timeLastRxPacket.GetSeconds()
				  - i->second.timeFirstTxPacket.GetSeconds();

	    statDurationTX = i->second.timeLastTxPacket.GetSeconds()
				  - i->second.timeFirstTxPacket.GetSeconds();
      if (t.protocol == 6)
        {
          protoStream.str ("TCP");
        }
      if (t.protocol == 17)
        {
          protoStream.str ("UDP");
        }
      /*outFile << "Flow " << i->first << " (" << t.sourceAddress << ":" << t.sourcePort << " -> " << t.destinationAddress << ":" << t.destinationPort << ") proto " << protoStream.str () << "\n";
      outFile << "  Tx Packets: " << i->second.txPackets << "\n";
      outFile << "  Tx Bytes:   " << i->second.txBytes << "\n";
      outFile << "  TxOffered:  " << i->second.txBytes * 8.0 / (simTime - udpAppStartTime) / 1000 / 1000  << " Mbps\n";
      outFile << "  Rx Bytes:   " << i->second.rxBytes << "\n";*/
      std::cout << "Flow " << i->first << " (" << t.sourceAddress << ":" << t.sourcePort << " -> " << t.destinationAddress << ":" << t.destinationPort << ") proto " << protoStream.str () << "\n";
      std::cout << "  Tx Packets: " << i->second.txPackets << "\n";
      std::cout << "  Tx Bytes:   " << i->second.txBytes << "\n";
      std::cout << "  TxOffered:  " << i->second.txBytes * 8.0 / statDurationTX / 1000 / 1000 << " Mbps\n";
      std::cout << "  Rx Bytes:   " << i->second.rxBytes << std::endl;


      if (i->second.rxPackets > 0)
        {
          // Measure the duration of the flow from receiver's perspective
          //double rxDuration = i->second.timeLastRxPacket.GetSeconds () - i->second.timeFirstTxPacket.GetSeconds ();
          double rxDuration = (simTime - udpAppStartTime);

          averageFlowThroughput += i->second.rxBytes * 8.0 / rxDuration / 1000 / 1000;
          averageFlowDelay += 1000 * i->second.delaySum.GetSeconds () / i->second.rxPackets;

          /*outFile << "  Throughput: " << i->second.rxBytes * 8.0 / rxDuration / 1000 / 1000  << " Mbps\n";
          outFile << "  Mean delay:  " << 1000 * i->second.delaySum.GetSeconds () / i->second.rxPackets << " ms\n";
          //outFile << "  Mean upt:  " << i->second.uptSum / i->second.rxPackets / 1000/1000 << " Mbps \n";
          outFile << "  Mean jitter:  " << 1000 * i->second.jitterSum.GetSeconds () / i->second.rxPackets  << " ms\n";*/
          std::cout << "  Throughput: " << i->second.rxBytes * 8.0 / statDurationRX / 1000 / 1000  << " Mbps\n";
          std::cout << "  Mean delay:  " << 1000 * i->second.delaySum.GetSeconds () / i->second.rxPackets << " ms\n";
          //std::cout << "  Mean upt:  " << i->second.uptSum / i->second.rxPackets / 1000/1000 << " Mbps \n";
          std::cout << "  Mean jitter:  " << 1000 * i->second.jitterSum.GetSeconds () / i->second.rxPackets  << " ms\n";

        }
      else
        {
          /*outFile << "  Throughput:  0 Mbps\n";
          outFile << "  Mean delay:  0 ms\n";
          outFile << "  Mean jitter: 0 ms\n";*/
          std::cout << "  Throughput:  0 Mbps\n";
          std::cout << "  Mean delay:  0 ms\n";
          std::cout << "  Mean jitter: 0 ms\n";
        }
      //outFile << "  Rx Packets: " << i->second.rxPackets << "\n";
      std::cout << "  Rx Packets: " << i->second.rxPackets << std::endl;
    }

  /*outFile << "\n\n  Mean flow throughput: " << averageFlowThroughput / stats.size () << "\n";
  outFile << "  Mean flow delay: " << averageFlowDelay / stats.size () << "\n";*/

  std::cout << "\n  Mean flow throughput: " << averageFlowThroughput / stats.size() << "\n";
  std::cout << "  Mean flow delay: " << averageFlowDelay / stats.size () << "\n";


  std::string dl_results,ul_results,dl_results2,ul_results2;
  dl_results = outputDir + "/" + "DL_" + NameFile + ".txt";
  ul_results = outputDir + "/" + "UL_" + NameFile + ".txt";
  dl_results2 = outputDir2 + "/" + "DL_" + NameFile + ".txt";
  ul_results2 = outputDir2 + "/" + "UL_" + NameFile + ".txt";

  Ptr<OutputStreamWrapper> DLstreamMetricsInit = asciiTraceHelper.CreateFileStream((dl_results));
  *DLstreamMetricsInit->GetStream()
              << "Flow_ID, Lost_Packets, Tx_Packets, Tx_Bytes, TxOffered(Mbps),  Rx_Packets, Rx_Bytes, T_put(Mbps), Mean_Delay_Rx_Packets, Mean_Jitter, Packet_Loss_Ratio"
              << std::endl;

  Ptr<OutputStreamWrapper> ULstreamMetricsInit = asciiTraceHelper.CreateFileStream((ul_results));
  *ULstreamMetricsInit->GetStream()
              << "Flow_ID, Lost_Packets, Tx_Packets, Tx_Bytes, TxOffered(Mbps),  Rx_Packets, Rx_Bytes, T_put(Mbps), Mean_Delay_Rx_Packets, Mean_Jitter, Packet_Loss_Ratio"
              << std::endl;

  statDurationTX = 0;
  statDurationRX = 0;
  //Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowHelper.GetClassifier());
  //std::map<FlowId, FlowMonitor::FlowStats> stats = flowMonitor->GetFlowStats();
  uint16_t DlPort = 1234;
  uint16_t UlPort = DlPort + gNbNum * ueNumScenario + 1;
  for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator iter =
      stats.begin(); iter != stats.end(); ++iter)
    {
      // some metrics calculation
      statDurationRX = iter->second.timeLastRxPacket.GetSeconds()
                    - iter->second.timeFirstTxPacket.GetSeconds();

      statDurationTX = iter->second.timeLastTxPacket.GetSeconds()
                    - iter->second.timeFirstTxPacket.GetSeconds();

      double meanDelay, meanJitter, packetLossRatio, txTput, rxTput;//,NavComsumption,NavModemComsumption;
      if (iter->second.rxPackets > 0)
        {
          meanDelay = (iter->second.delaySum.GetSeconds()
              / iter->second.rxPackets);
        }
      else // this value is set to zero because the STA is not receiving any packet
        {
          meanDelay = 0;
        }
      //
      if (iter->second.rxPackets > 1)
        {
          meanJitter = (iter->second.jitterSum.GetSeconds()
              / (iter->second.rxPackets - 1));
        }
      else // this value is set to zero because the STA is not receiving any packet
        {
          meanJitter = 0;
        }
      //
      if (statDurationTX > 0)
        {
          txTput = iter->second.txBytes * 8.0 / statDurationTX / 1000 / 1000;
        }
      else
        {
          txTput = 0;
        }
      //
      if (statDurationRX > 0)
        {
          rxTput = iter->second.rxBytes * 8.0 / statDurationRX / 1000 / 1000;
        }
      else
        {
          rxTput = 0;
        }
      //
      if ((iter->second.lostPackets > 0) & (iter->second.rxPackets > 0))
        {
          packetLossRatio = (double) (iter->second.lostPackets
              / (double) (iter->second.rxPackets + iter->second.lostPackets));
        }
      else
        {
          packetLossRatio = 0;
        }
       /*if(iter->first == auv.Get(0)->GetId()){
    	   NavComsumption = energyModel->GetTotalEnergyConsumption ();
           NavModemComsumption = basicSourcePtr ->GetInitialEnergy() - basicSourcePtr -> GetRemainingEnergy();
       }else{
    	   NavComsumption=0;
    	   NavModemComsumption=0;
       }*/
      //
      	   Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow(iter->first);
      //
           Ptr<OutputStreamWrapper> streamMetricsInit = NULL;
           // Get file pointer for DL, if DL flow (using port and IP address to assure correct result)
           std::cout << "\nFlow: " << iter->first  <<std::endl;
           std::cout << "  t destination port " << t.destinationPort  <<std::endl;
           std::cout << "  source address " << internetIpIfaces.GetAddress(1)  <<std::endl;
           std::cout << "  t source address " << t.sourceAddress  <<std::endl;

           std::cout << "  t destination port " << t.destinationPort  <<std::endl;
           std::cout << "  sink address " << ueIpIface.GetAddress (0)  <<std::endl;
           std::cout << "  t destination address " << t.destinationAddress  << "\n";
           if ((t.destinationPort == DlPort)
               || (t.sourceAddress == remoteHostAddr))
             {
               streamMetricsInit = DLstreamMetricsInit;
               DlPort++;
             }
           // Get file pointer for UL, if UL flow (using port and IP address to assure correct result))
           //else if ((t.destinationPort == UlPort)
		   else if ((t.destinationPort == UlPort)
               || (t.destinationAddress == remoteHostAddr))
             {
               streamMetricsInit = ULstreamMetricsInit;
               UlPort++;
             }
           //
           if (streamMetricsInit)
             {

               *streamMetricsInit->GetStream() << (iter->first ) << ", "
                   << (iter->second.lostPackets) << ", "
                   //
                   << (iter->second.txPackets) << ", "
                   //
                   << (iter->second.txBytes) << ", "
                   //
                   << txTput << ", "
                   //
                   << (iter->second.rxPackets) << ", "
                   //
                   << (iter->second.rxBytes) << ", "
                   //
                   << rxTput << ", "
                   //
                   << meanDelay << ", "
                   //
                   << meanJitter << ", "
                   //
                   << packetLossRatio
                   //
                   //<< NavComsumption << ", "
                   //
                   //<< NavModemComsumption
                   //
                   << std::endl;
             }
           else
             {
               //TODO: chance for an ASSERT
               if ( true )
                 {
                   std::cout << "Some problem to save metrics" << std::endl;
                   std::cout << "Flow ID: " << iter->first << ", Source Port: "
                       << t.sourcePort << ", Destination Port: " << t.destinationPort
                       << " (" << t.sourceAddress << " -> " << t.destinationAddress << ")" << std::endl;
                   std::cout << "gNB Address: " << t.destinationAddress << std::endl;
                   std::cout << "DLport: " << t.sourcePort << std::endl;
                   std::cout << "ULport: " << t.destinationPort << std::endl;
                 }
             }

           //m_bytesTotal =+ iter->second.rxPackets;
    }

  src.open(dl_results, std::ios::in | std::ios::binary);
  dst.open(dl_results2, std::ios::out | std::ios::binary);
  dst << src.rdbuf();

  src.close();
  dst.close();

  src.open(ul_results, std::ios::in | std::ios::binary);
  dst.open(ul_results2, std::ios::out | std::ios::binary);
  dst << src.rdbuf();

  src.close();
  dst.close();
  
  /*outFile.close ();

  std::ifstream f (filename.c_str ());

  if (f.is_open ())
    {
      std::cout << f.rdbuf ();
    }
    */
  toc();
  Simulator::Destroy ();
  return 0;
  }


