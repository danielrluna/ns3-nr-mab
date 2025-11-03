#include "ns3/core-module.h"
#include "ns3/config-store.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/internet-apps-module.h"
#include "ns3/applications-module.h"
#include "ns3/mobility-module.h"
#include "ns3/log.h"
#include "ns3/point-to-point-helper.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/nr-helper.h"
#include "ns3/nr-point-to-point-epc-helper.h"
#include "ns3/ipv4-global-routing-helper.h"
#include "ns3/config-store-module.h"
#include "ns3/bandwidth-part-gnb.h"
#include "ns3/nr-module.h"
#include "ns3/antenna-module.h"


using namespace ns3;

NS_LOG_COMPONENT_DEFINE ("3gppChannelFdmLteComponentCarriersExample");


int
main (int argc, char *argv[])
{
  uint16_t gNbNum = 1;
  uint16_t ueNumPergNb = 1;

  uint8_t numBands = 1;
  double centralFrequencyBand38 = 27.7e9;
  double centralFrequencyBand27 = 28.7e9;
  double centralFrequencyBwp0 =27.6e9;
  double centralFrequencyBwp1 =27.8e9;
  double centralFrequencyBwp2 =28.7e9;
  double bandwidthBand38 = 0.85e9;
  double bandwidth = 200e6;
  double bandwidth2= 200e6;
 
  uint16_t numerologyBwp0 = 0;
  uint16_t numerologyBwp1 = 0;
  uint16_t numerologyBwp2 = 0;
  

  double totalTxPower = 13;
  std::string pattern = "DL|S|UL|UL|DL|DL|S|UL|UL|DL|"; // Pattern can be e.g. "DL|S|UL|UL|DL|DL|S|UL|UL|DL|"
  std::string patternDL = "DL|DL|DL|DL|DL|DL|DL|DL|DL|DL|";
  std::string patternUL = "UL|UL|UL|UL|UL|UL|UL|UL|UL|UL|";
  std::string operationMode = "TDD";  // TDD or FDD (mixed TDD and FDD mode)

  bool cellScan = false;
  double beamSearchAngleStep = 10.0;

  uint32_t udpPacketSizeUll = 915;
  uint32_t udpPacketSizeBe = 915;
  uint32_t lambdaUll = 10000;
  uint32_t lambdaBe = 10000;

 
  bool enableVideo = true;
  bool enableVoice = true;
  bool enableLowLat = true;

 
  bool logging = false;

  std::string simTag = "default";
  std::string outputDir = "./";

  double simTime = 1.4; // seconds
  double udpAppStartTime = 0.4; //seconds

  int cenario = 2;

  CommandLine cmd;

  cmd.Parse (argc, argv);

  NS_ABORT_IF (numBands < 1);
  

  if (logging)
    {
//      LogComponentEnable ("Nr3gppPropagationLossModel", LOG_LEVEL_ALL);
//      LogComponentEnable ("Nr3gppBuildingsPropagationLossModel", LOG_LEVEL_ALL);
//      LogComponentEnable ("Nr3gppChannel", LOG_LEVEL_ALL);
//      LogComponentEnable ("UdpClient", LOG_LEVEL_INFO);
//      LogComponentEnable ("UdpServer", LOG_LEVEL_INFO);
//      LogComponentEnable ("LtePdcp", LOG_LEVEL_INFO);
//      LogComponentEnable ("BwpManagerGnb", LOG_LEVEL_INFO);
//      LogComponentEnable ("BwpManagerAlgorithm", LOG_LEVEL_INFO);
      LogComponentEnable ("NrGnbPhy", LOG_LEVEL_INFO);
      LogComponentEnable ("NrUePhy", LOG_LEVEL_INFO);
//      LogComponentEnable ("NrGnbMac", LOG_LEVEL_INFO);
//      LogComponentEnable ("NrUeMac", LOG_LEVEL_INFO);
    }

  // create base stations and mobile terminals
  NodeContainer gNbNodes;
  NodeContainer ueNodes;
  MobilityHelper mobility;

  double gNbHeight = 10;
  double ueHeight = 1.5;

  gNbNodes.Create (gNbNum);
  ueNodes.Create (ueNumPergNb * gNbNum);

  Ptr<ListPositionAllocator> apPositionAlloc = CreateObject<ListPositionAllocator> ();
  Ptr<ListPositionAllocator> staPositionAlloc = CreateObject<ListPositionAllocator> ();
  int32_t yValue = 0.0;

  for (uint32_t i = 1; i <= gNbNodes.GetN (); ++i)
    {
      // 2.0, -2.0, 6.0, -6.0, 10.0, -10.0, ....
      if (i % 2 != 0)
        {
          yValue = static_cast<int> (i) * 30;
        }
      else
        {
          yValue = -yValue;
        }

      apPositionAlloc->Add (Vector (0.0, yValue, gNbHeight));


      // 1.0, -1.0, 3.0, -3.0, 5.0, -5.0, ...
      double xValue = 0.0;
      for (uint32_t j = 1; j <= ueNumPergNb; ++j)
        {
          if (j % 2 != 0)
            {
              xValue = j;
            }
          else
            {
              xValue = -xValue;
            }

          if (yValue > 0)
            {
              staPositionAlloc->Add (Vector (xValue, 10, ueHeight));
            }
          else
            {
              staPositionAlloc->Add (Vector (xValue, -10, ueHeight));
            }
        }
    }

  mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
  mobility.SetPositionAllocator (apPositionAlloc);
  mobility.Install (gNbNodes);

  mobility.SetPositionAllocator (staPositionAlloc);
  mobility.Install (ueNodes);


  Ptr<NrPointToPointEpcHelper> epcHelper = CreateObject<NrPointToPointEpcHelper> ();
  Ptr<IdealBeamformingHelper> idealBeamformingHelper = CreateObject<IdealBeamformingHelper>();
  Ptr<NrHelper> nrHelper = CreateObject<NrHelper> ();

  nrHelper->SetBeamformingHelper (idealBeamformingHelper);
  nrHelper->SetEpcHelper (epcHelper);

  nrHelper->SetPathlossAttribute ("ShadowingEnabled", BooleanValue (false));
  epcHelper->SetAttribute ("S1uLinkDelay", TimeValue (MilliSeconds (0)));

  if (cellScan)
    {
      idealBeamformingHelper->SetAttribute ("BeamformingMethod", TypeIdValue (CellScanBeamforming::GetTypeId ()));
      idealBeamformingHelper->SetBeamformingAlgorithmAttribute ("BeamSearchAngleStep", DoubleValue (beamSearchAngleStep));
    }
  else
    {
      idealBeamformingHelper->SetAttribute ("BeamformingMethod", TypeIdValue (QuasiOmniDirectPathBeamforming::GetTypeId ()));
    }
  Config::SetDefault ("ns3::LteRlcUm::MaxTxBufferSize", UintegerValue (999999999));

  std::string errorModel = "ns3::NrLteMiErrorModel";
  // Scheduler
  nrHelper->SetSchedulerAttribute ("FixedMcsDl", BooleanValue (false));
  nrHelper->SetSchedulerAttribute ("FixedMcsUl", BooleanValue (false));

  // Error Model: UE and GNB with same spectrum error model.
  nrHelper->SetUlErrorModel (errorModel);
  nrHelper->SetDlErrorModel (errorModel);

  // Both DL and UL AMC will have the same model behind.
  nrHelper->SetGnbDlAmcAttribute ("AmcModel", EnumValue (NrAmc::ErrorModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel
  nrHelper->SetGnbUlAmcAttribute ("AmcModel", EnumValue (NrAmc::ErrorModel)); // NrAmc::ShannonModel or NrAmc::ErrorModel

  /*
   * Adjust the average number of Reference symbols per RB only for LTE case,
   * which is larger than in NR. We assume a value of 4 (could be 3 too).
   */
  nrHelper->SetGnbDlAmcAttribute ("NumRefScPerRb", UintegerValue (2));
  nrHelper->SetGnbUlAmcAttribute ("NumRefScPerRb", UintegerValue (2));
  nrHelper->SetGnbMacAttribute ("NumRbPerRbg", UintegerValue (4));
  nrHelper->SetSchedulerAttribute ("DlCtrlSymbols", UintegerValue (1));
  nrHelper->SetSchedulerTypeId (TypeId::LookupByName ("ns3::NrMacSchedulerOfdmaPF"));

 uint8_t numCcs1 = 2;
 uint8_t numCcs2 = 1;

  BandwidthPartInfoPtrVector allBwps;

  OperationBandInfo band38;
  OperationBandInfo band27;

  std::unique_ptr<ComponentCarrierInfo> cc0 (new ComponentCarrierInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp0 (new BandwidthPartInfo ());
  
  std::unique_ptr<ComponentCarrierInfo> cc1 (new ComponentCarrierInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp1 (new BandwidthPartInfo ());

  std::unique_ptr<ComponentCarrierInfo> cc2 (new ComponentCarrierInfo ());
  std::unique_ptr<BandwidthPartInfo> bwp2 (new BandwidthPartInfo ());


  if (cenario == 1 ) { 
  
  //(CC1 - BWP0)
  // Component Carrier 0

  band38.m_centralFrequency  = centralFrequencyBand38;
  band38.m_channelBandwidth = bandwidthBand38;
  band38.m_lowerFrequency = band38.m_centralFrequency - band38.m_channelBandwidth / 2;
  band38.m_higherFrequency = band38.m_centralFrequency + band38.m_channelBandwidth / 2;
 

  cc0->m_ccId = 0;
  cc0->m_centralFrequency = centralFrequencyBwp0;
  cc0->m_channelBandwidth = bandwidth;
  cc0->m_lowerFrequency = cc0->m_centralFrequency - cc0->m_channelBandwidth / 2;
  cc0->m_higherFrequency = cc0->m_centralFrequency + cc0->m_channelBandwidth / 2;

  // BWP 0
  
  bwp0->m_bwpId = 0;
  bwp0->m_centralFrequency = cc0->m_centralFrequency;
  bwp0->m_channelBandwidth = cc0->m_channelBandwidth;
  bwp0->m_lowerFrequency = cc0->m_lowerFrequency;
  bwp0->m_higherFrequency = cc0->m_higherFrequency;

  cc0->AddBwp (std::move (bwp0));

   // Component Carrier 1
 
  cc1->m_ccId = 1;
  cc1->m_centralFrequency = centralFrequencyBwp1;
  cc1->m_channelBandwidth = bandwidth;
  cc1->m_lowerFrequency = cc1->m_centralFrequency - cc1->m_channelBandwidth / 2;
  cc1->m_higherFrequency = cc1->m_centralFrequency + cc1->m_channelBandwidth / 2;

  bwp1->m_bwpId = 1;
  bwp1->m_centralFrequency = cc1->m_centralFrequency;
  bwp1->m_channelBandwidth = cc1->m_channelBandwidth;
  bwp1->m_lowerFrequency = cc1->m_lowerFrequency;
  bwp1->m_higherFrequency = cc1->m_higherFrequency;

  cc1->AddBwp (std::move (bwp1));
   
  band38.AddCc (std::move (cc0));
  band38.AddCc (std::move (cc1));

  nrHelper->InitializeOperationBand (&band38);

  allBwps = CcBwpCreator::GetAllBwps ({band38});

  }
  if (cenario == 2) {

  band27.m_centralFrequency  = centralFrequencyBand27;
  band27.m_channelBandwidth = bandwidthBand38;
  band27.m_lowerFrequency = band27.m_centralFrequency - band27.m_channelBandwidth / 2;
  band27.m_higherFrequency = band27.m_centralFrequency + band27.m_channelBandwidth / 2;
 

  cc2->m_ccId = 0;
  cc2->m_centralFrequency = centralFrequencyBwp2;
  cc2->m_channelBandwidth = bandwidth2;
  cc2->m_lowerFrequency = cc2->m_centralFrequency - cc2->m_channelBandwidth / 2;
  cc2->m_higherFrequency = cc2->m_centralFrequency + cc2->m_channelBandwidth / 2;

  bwp2->m_bwpId = 0;
  bwp2->m_centralFrequency = cc2->m_centralFrequency;
  bwp2->m_channelBandwidth = cc2->m_channelBandwidth;
  bwp2->m_lowerFrequency = cc2->m_lowerFrequency;
  bwp2->m_higherFrequency = cc2->m_higherFrequency;

  cc2->AddBwp (std::move (bwp2));   

  band27.AddCc (std::move (cc2));


  nrHelper->InitializeOperationBand (&band27);
  
  allBwps = CcBwpCreator::GetAllBwps ({band27});
 
  }

   

  // Antennas for all the UEs
  nrHelper->SetUeAntennaAttribute ("NumRows", UintegerValue (1));
  nrHelper->SetUeAntennaAttribute ("NumColumns", UintegerValue (1));
  nrHelper->SetUeAntennaAttribute ("AntennaElement", PointerValue (CreateObject<IsotropicAntennaModel> ()));

  // Antennas for all the gNbs
  nrHelper->SetGnbAntennaAttribute ("NumRows", UintegerValue (2));
  nrHelper->SetGnbAntennaAttribute ("NumColumns", UintegerValue (2));
  nrHelper->SetGnbAntennaAttribute ("AntennaElement", PointerValue (CreateObject<IsotropicAntennaModel> ()));


  //Assign each flow type to a BWP
  //uint32_t bwpIdForLowLat = 0;
  uint32_t bwpIdForVoice = 0;
  uint32_t bwpIdForVideo = 1;
  uint32_t bwpIdForLowLat = 0;


  if (cenario == 1 ) {
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("GBR_CONV_VOICE", UintegerValue (bwpIdForVoice));
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_VIDEO_TCP_PREMIUM", UintegerValue (bwpIdForVideo));
  }
  if (cenario == 2) {
  nrHelper->SetGnbBwpManagerAlgorithmAttribute ("NGBR_LOW_LAT_EMBB", UintegerValue (bwpIdForLowLat));
  }
  if(cenario == 1) {
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("GBR_CONV_VOICE", UintegerValue (bwpIdForVoice));
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_VIDEO_TCP_PREMIUM", UintegerValue (bwpIdForVideo));
  }
  if (cenario == 2) {
  nrHelper->SetUeBwpManagerAlgorithmAttribute ("NGBR_LOW_LAT_EMBB", UintegerValue (bwpIdForLowLat));
  }


  // install nr net devices
  NetDeviceContainer enbNetDev = nrHelper->InstallGnbDevice (gNbNodes, allBwps);
  NetDeviceContainer ueNetDev = nrHelper->InstallUeDevice (ueNodes, allBwps);

  int64_t randomStream = 1;
  randomStream += nrHelper->AssignStreams (enbNetDev, randomStream);
  randomStream += nrHelper->AssignStreams (ueNetDev, randomStream);

  if (cenario == 1 ) {
  // Share the total transmission power among CCs proportionally with the BW
  double x = pow (10, totalTxPower / 10);
  double totalBandwidth = numCcs1 * bandwidth;
  

  
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("Numerology", UintegerValue (numerologyBwp0));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("TxPower",
                                                            DoubleValue (10 * log10 ((band38.GetBwpAt (0, 0)->m_channelBandwidth / totalBandwidth) * x)));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("Pattern", StringValue (pattern));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("RbOverhead", DoubleValue (0.1));

  nrHelper->GetGnbPhy (enbNetDev.Get (0), 1)->SetAttribute ("Numerology", UintegerValue (numerologyBwp1));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 1)->SetAttribute ("TxPower",
                                                            DoubleValue (10 * log10 ((band38.GetBwpAt (0, 0)->m_channelBandwidth / totalBandwidth) * x)));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 1)->SetAttribute ("Pattern", StringValue (pattern));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 1)->SetAttribute ("RbOverhead", DoubleValue (0.1));

  }
  if (cenario==2) {

  double x = pow (10, totalTxPower / 10);
  double totalBandwidth = numCcs2 * bandwidth;
  
  
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("Numerology", UintegerValue (numerologyBwp2));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("TxPower",
                                                            DoubleValue (10 * log10 ((band27.GetBwpAt (0, 0)->m_channelBandwidth / totalBandwidth) * x)));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("Pattern", StringValue (pattern));
  nrHelper->GetGnbPhy (enbNetDev.Get (0), 0)->SetAttribute ("RbOverhead", DoubleValue (0.1));

  }
 
  // When all the configuration is done, explicitly call UpdateConfig ()
  for (auto it = enbNetDev.Begin (); it != enbNetDev.End (); ++it)
    {
      DynamicCast<NrGnbNetDevice> (*it)->UpdateConfig ();
    }

  for (auto it = ueNetDev.Begin (); it != ueNetDev.End (); ++it)
    {
      DynamicCast<NrUeNetDevice> (*it)->UpdateConfig ();
    }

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
  internet.Install (ueNodes);
  Ipv4InterfaceContainer ueIpIface;
  ueIpIface = epcHelper->AssignUeIpv4Address (NetDeviceContainer (ueNetDev));

  // Set the default gateway for the UEs
  for (uint32_t j = 0; j < ueNodes.GetN (); ++j)
    {
      Ptr<Ipv4StaticRouting> ueStaticRouting = ipv4RoutingHelper.GetStaticRouting (ueNodes.Get (j)->GetObject<Ipv4> ());
      ueStaticRouting->SetDefaultRoute (epcHelper->GetUeDefaultGatewayAddress (), 1);
    }

  // attach UEs to the closest eNB
  nrHelper->AttachToClosestEnb (ueNetDev, enbNetDev);

  
  ApplicationContainer serverApps;
  UdpClientHelper dlClientVideo;
  UdpClientHelper ulClientVoice;
  UdpClientHelper dlClientLowLat;

  EpsBearer videoBearer (EpsBearer::NGBR_VIDEO_TCP_PREMIUM);
  EpsBearer voiceBearer (EpsBearer::GBR_CONV_VOICE);
  EpsBearer lowLatBearer (EpsBearer::NGBR_LOW_LAT_EMBB);
 
  Ptr<EpcTft> voiceTft = Create<EpcTft> ();
  Ptr<EpcTft> lowLatTft = Create<EpcTft> ();
  Ptr<EpcTft> videoTft = Create<EpcTft> ();


  if (cenario == 1) { 

    uint16_t ulPortVoice = 1235;
    uint16_t dlPortVideo = 1236;
 
    UdpServerHelper ulPacketSinkVoice (ulPortVoice);
    UdpServerHelper dlPacketSinkVideo (dlPortVideo);


    serverApps.Add (ulPacketSinkVoice.Install (remoteHost));
    serverApps.Add (dlPacketSinkVideo.Install (ueNodes));

    ulClientVoice.SetAttribute ("RemotePort", UintegerValue (ulPortVoice));
    ulClientVoice.SetAttribute ("MaxPackets", UintegerValue (0xFFFFFFFF));
    ulClientVoice.SetAttribute ("PacketSize", UintegerValue (udpPacketSizeBe));
    ulClientVoice.SetAttribute ("Interval", TimeValue (Seconds (1.0 / lambdaBe)));

    

    // The filter for the voice traffic
    
    EpcTft::PacketFilter ulpfVoice;
    ulpfVoice.localPortStart = ulPortVoice;
    ulpfVoice.localPortEnd = ulPortVoice;
    ulpfVoice.direction = EpcTft::UPLINK;
    voiceTft->Add (ulpfVoice);

    //Video configuration and object creation:
  
    dlClientVideo.SetAttribute ("RemotePort", UintegerValue (dlPortVideo));
    dlClientVideo.SetAttribute ("MaxPackets", UintegerValue (0xFFFFFFFF));
    dlClientVideo.SetAttribute ("PacketSize", UintegerValue (udpPacketSizeUll));
    dlClientVideo.SetAttribute ("Interval", TimeValue (Seconds (1.0 / lambdaUll)));

    // The bearer that will carry video traffic

    // The filter for the video traffic
    
    EpcTft::PacketFilter dlpfVideo;
    dlpfVideo.localPortStart = dlPortVideo;
    dlpfVideo.localPortEnd = dlPortVideo;
    videoTft->Add (dlpfVideo);
  } 
  if (cenario==2) { 

    uint16_t dlPortLowLat = 1234;
 
    dlClientLowLat.SetAttribute ("RemotePort", UintegerValue (dlPortLowLat));
    dlClientLowLat.SetAttribute ("MaxPackets", UintegerValue (0xFFFFFFFF));
    dlClientLowLat.SetAttribute ("PacketSize", UintegerValue (udpPacketSizeBe));
    dlClientLowLat.SetAttribute ("Interval", TimeValue (Seconds (1.0 / lambdaBe)));

    
  // The filter for the low-latency traffic
    
    EpcTft::PacketFilter dlpfLowLat;
    dlpfLowLat.localPortStart = dlPortLowLat;
    dlpfLowLat.localPortEnd = dlPortLowLat;
    lowLatTft->Add (dlpfLowLat);
  }

ApplicationContainer clientApps;


if (cenario == 1 ) { 

     for (uint32_t i = 0; i < ueNodes.GetN (); ++i)
    {
      Ptr<Node> ue = ueNodes.Get (i);
      Ptr<NetDevice> ueDevice = ueNetDev.Get (i);
      Address ueAddress = ueIpIface.GetAddress (i);
        if (enableVideo)
          {
            dlClientVideo.SetAttribute ("RemoteAddress", AddressValue (ueAddress));
            clientApps.Add (dlClientVideo.Install (remoteHost));

            nrHelper->ActivateDedicatedEpsBearer (ueDevice, videoBearer, videoTft);
          }

        if (enableVoice)
          {
            ulClientVoice.SetAttribute ("RemoteAddress", AddressValue (internetIpIfaces.GetAddress (1)));
            clientApps.Add (ulClientVoice.Install (ue));

            nrHelper->ActivateDedicatedEpsBearer (ueDevice, voiceBearer, voiceTft);
        }
    
      
    }
  }

if (cenario==2){

  for (uint32_t i = 0; i < ueNodes.GetN (); ++i)
    {
      Ptr<Node> ue = ueNodes.Get (i);
      Ptr<NetDevice> ueDevice = ueNetDev.Get (i);
      Address ueAddress = ueIpIface.GetAddress (i);
      
        if (enableLowLat)
         {
            dlClientLowLat.SetAttribute ("RemoteAddress", AddressValue (ueAddress));
            clientApps.Add (dlClientLowLat.Install (remoteHost));

            nrHelper->ActivateDedicatedEpsBearer (ueDevice, lowLatBearer, lowLatTft);
         } 
     
     }

  }

  // start UDP server and client apps
  serverApps.Start (Seconds (udpAppStartTime));
  clientApps.Start (Seconds (udpAppStartTime));
  serverApps.Stop (Seconds (simTime));
  clientApps.Stop (Seconds (simTime));

  // enable the traces provided by the nr module
  nrHelper->EnableTraces ();


  FlowMonitorHelper flowmonHelper;
  NodeContainer endpointNodes;
  endpointNodes.Add (remoteHost);
  endpointNodes.Add (ueNodes);

  Ptr<ns3::FlowMonitor> monitor = flowmonHelper.Install (endpointNodes);
  monitor->SetAttribute ("DelayBinWidth", DoubleValue (0.001));
  monitor->SetAttribute ("JitterBinWidth", DoubleValue (0.001));
  monitor->SetAttribute ("PacketSizeBinWidth", DoubleValue (20));

  Simulator::Stop (Seconds (simTime));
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

  std::ofstream outFile;
  std::string filename = outputDir + "/" + simTag;
  outFile.open (filename.c_str (), std::ofstream::out | std::ofstream::trunc);
  if (!outFile.is_open ())
    {
      std::cerr << "Can't open file " << filename << std::endl;
      return 1;
    }

  outFile.setf (std::ios_base::fixed);

  for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator i = stats.begin (); i != stats.end (); ++i)
    {
      Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow (i->first);
      std::stringstream protoStream;
      protoStream << (uint16_t) t.protocol;
      if (t.protocol == 6)
        {
          protoStream.str ("TCP");
        }
      if (t.protocol == 17)
        {
          protoStream.str ("UDP");
        }
      outFile << "Flow " << i->first << " (" << t.sourceAddress << ":" << t.sourcePort << " -> " << t.destinationAddress << ":" << t.destinationPort << ") proto " << protoStream.str () << "\n";
      outFile << "  Tx Packets: " << i->second.txPackets << "\n";
      outFile << "  Tx Bytes:   " << i->second.txBytes << "\n";
      outFile << "  TxOffered:  " << i->second.txBytes * 8.0 / (simTime - udpAppStartTime) / 1000 / 1000  << " Mbps\n";
      outFile << "  Rx Bytes:   " << i->second.rxBytes << "\n";
      if (i->second.rxPackets > 0)
        {
          // Measure the duration of the flow from receiver's perspective
          //double rxDuration = i->second.timeLastRxPacket.GetSeconds () - i->second.timeFirstTxPacket.GetSeconds ();
          double rxDuration = (simTime - udpAppStartTime);

          averageFlowThroughput += i->second.rxBytes * 8.0 / rxDuration / 1000 / 1000;
          averageFlowDelay += 1000 * i->second.delaySum.GetSeconds () / i->second.rxPackets;

          outFile << "  Throughput: " << i->second.rxBytes * 8.0 / rxDuration / 1000 / 1000  << " Mbps\n";
          outFile << "  Mean delay:  " << 1000 * i->second.delaySum.GetSeconds () / i->second.rxPackets << " ms\n";
          //outFile << "  Mean upt:  " << i->second.uptSum / i->second.rxPackets / 1000/1000 << " Mbps \n";
          outFile << "  Mean jitter:  " << 1000 * i->second.jitterSum.GetSeconds () / i->second.rxPackets  << " ms\n";
        }
      else
        {
          outFile << "  Throughput:  0 Mbps\n";
          outFile << "  Mean delay:  0 ms\n";
          outFile << "  Mean jitter: 0 ms\n";
        }
      outFile << "  Rx Packets: " << i->second.rxPackets << "\n";
    }

  outFile << "\n\n  Aggregated throughput: " << averageFlowThroughput << "\n";
  outFile << "  Mean flow throughput: " << averageFlowThroughput / stats.size () << "\n";
  outFile << "  Mean flow delay: " << averageFlowDelay / stats.size () << "\n";

  outFile.close ();

  std::ifstream f (filename.c_str ());

  if (f.is_open ())
    {
      std::cout << f.rdbuf ();
    }

  Simulator::Destroy ();
  return 0;
}


