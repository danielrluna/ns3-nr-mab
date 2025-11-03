/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2008 INRIA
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
 * Author: Mohamed Amine Ismail <amine.ismail@sophia.inria.fr>
 */
#include "udp-poisson-helper.h"
#include "ns3/udp-server-poisson.h"
#include "ns3/udp-client-poisson.h"
#include "ns3/udp-trace-client.h"
#include "ns3/uinteger.h"
#include "ns3/string.h"

namespace ns3 {

UdpPoissonServerHelper::UdpPoissonServerHelper ()
{
  m_factory.SetTypeId (UdpPoissonServer::GetTypeId ());
}

UdpPoissonServerHelper::UdpPoissonServerHelper (uint16_t port)
{
  m_factory.SetTypeId (UdpPoissonServer::GetTypeId ());
  SetAttribute ("Port", UintegerValue (port));
}

void
UdpPoissonServerHelper::SetAttribute (std::string name, const AttributeValue &value)
{
  m_factory.Set (name, value);
}

ApplicationContainer
UdpPoissonServerHelper::Install (NodeContainer c)
{
  ApplicationContainer apps;
  for (NodeContainer::Iterator i = c.Begin (); i != c.End (); ++i)
    {
      Ptr<Node> node = *i;

      m_server = m_factory.Create<UdpPoissonServer> ();
      node->AddApplication (m_server);
      apps.Add (m_server);

    }
  return apps;
}

Ptr<UdpPoissonServer>
UdpPoissonServerHelper::GetServer (void)
{
  return m_server;
}

UdpPoissonClientHelper::UdpPoissonClientHelper ()
{
  m_factory.SetTypeId (UdpPoissonClient::GetTypeId ());
}

UdpPoissonClientHelper::UdpPoissonClientHelper (Address address, uint16_t port)
{
  m_factory.SetTypeId (UdpPoissonClient::GetTypeId ());
  SetAttribute ("RemoteAddress", AddressValue (address));
  SetAttribute ("RemotePort", UintegerValue (port));
}

UdpPoissonClientHelper::UdpPoissonClientHelper (Address address)
{
  m_factory.SetTypeId (UdpPoissonClient::GetTypeId ());
  SetAttribute ("RemoteAddress", AddressValue (address));
}

void
UdpPoissonClientHelper::SetAttribute (std::string name, const AttributeValue &value)
{
  m_factory.Set (name, value);
}

ApplicationContainer
UdpPoissonClientHelper::Install (NodeContainer c)
{
  ApplicationContainer apps;
  for (NodeContainer::Iterator i = c.Begin (); i != c.End (); ++i)
    {
      Ptr<Node> node = *i;
      Ptr<UdpPoissonClient> client = m_factory.Create<UdpPoissonClient> ();
      node->AddApplication (client);
      apps.Add (client);
    }
  return apps;
}

UdpTracePoissonClientHelper::UdpTracePoissonClientHelper ()
{
  m_factory.SetTypeId (UdpTraceClient::GetTypeId ());
}

UdpTracePoissonClientHelper::UdpTracePoissonClientHelper (Address address, uint16_t port, std::string filename)
{
  m_factory.SetTypeId (UdpTraceClient::GetTypeId ());
  SetAttribute ("RemoteAddress", AddressValue (address));
  SetAttribute ("RemotePort", UintegerValue (port));
  SetAttribute ("TraceFilename", StringValue (filename));
}

UdpTracePoissonClientHelper::UdpTracePoissonClientHelper (Address address, std::string filename)
{
  m_factory.SetTypeId (UdpTraceClient::GetTypeId ());
  SetAttribute ("RemoteAddress", AddressValue (address));
  SetAttribute ("TraceFilename", StringValue (filename));
}

void
UdpTracePoissonClientHelper::SetAttribute (std::string name, const AttributeValue &value)
{
  m_factory.Set (name, value);
}

ApplicationContainer
UdpTracePoissonClientHelper::Install (NodeContainer c)
{
  ApplicationContainer apps;
  for (NodeContainer::Iterator i = c.Begin (); i != c.End (); ++i)
    {
      Ptr<Node> node = *i;
      Ptr<UdpTraceClient> client = m_factory.Create<UdpTraceClient> ();
      node->AddApplication (client);
      apps.Add (client);
    }
  return apps;
}

} // namespace ns3
