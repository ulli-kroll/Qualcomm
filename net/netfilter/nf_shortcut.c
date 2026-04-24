#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/inetdevice.h>
#include <linux/tcp.h>
#include <linux/ip.h>
#include <net/tcp.h>
#include <net/ip.h>
#include <linux/static_key.h>
#include <linux/rtnetlink.h>
#include <linux/netdevice.h>
#include <linux/if.h>

struct in_ifaddr *lan_ifa = NULL;
#define PORT_SMB 0x01bd
#define PORT_FTP 0x0014
#define PORT_FTP_MIN 0xc350
#define PORT_FTP_MAX 0xea60
DEFINE_STATIC_KEY_TRUE(lookup_lan_inf_needed);

int smb_lookup_lan_inf(void)
{
	struct net_device *lan_int = NULL;
	struct in_device *in_dev = NULL;
	struct in_ifaddr **ifap = NULL;
	struct in_ifaddr *ifa = NULL;
#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,35)
	lan_int = dev_get_by_name_rcu(&init_net, "br-lan");
#else
	lan_int = __dev_get_by_name("br-lan");
#endif
	if (lan_int)
		in_dev = __in_dev_get_rtnl(lan_int);
	if (in_dev) {
		for (ifap = &in_dev->ifa_list; (ifa = *ifap) != NULL;
		     ifap = &ifa->ifa_next) {
			if (!strncmp(lan_int->name, ifa->ifa_label, IFNAMSIZ))
			{
				//printk("find lan ifa %s", lan_int->name);
				lan_ifa = ifa;
				static_branch_disable(&lookup_lan_inf_needed);
				return 1; /* found */
			}
		}
	}
	return 0;
}

int smb_nf_local_in_hook(struct sk_buff *skb)
{
	if (static_branch_unlikely(&lookup_lan_inf_needed))
		return 0;
	if (skb->protocol == htons(ETH_P_IP)) {
		struct iphdr *iph = ip_hdr(skb);
		if ((IPPROTO_TCP == iph->protocol) && (iph->daddr == lan_ifa->ifa_local)) {
			struct tcphdr *th = tcp_hdr(skb);
			if (th->syn == 0 && (th->dest == htons(PORT_SMB) || th->dest == htons(PORT_FTP) \
				|| (th->dest >= htons(PORT_FTP_MIN) && th->dest <= htons(PORT_FTP_MAX))))
				return 1;
			else
				return 0;
		}
	}
	return 0;
}
EXPORT_SYMBOL(smb_nf_local_in_hook);

int smb_nf_pre_routing_hook(struct sk_buff *skb)
{
	if (static_branch_unlikely(&lookup_lan_inf_needed) && !smb_lookup_lan_inf())
		return 0;
	if (skb->protocol == htons(ETH_P_IP)) {
		struct iphdr *iph = ip_hdr(skb);
		if ((IPPROTO_TCP == iph->protocol) && (iph->daddr == lan_ifa->ifa_local)) {
			struct tcphdr *th = NULL;
			th = (struct tcphdr *)(((unsigned char *)iph) + iph->ihl * 4);
			if (th->syn == 0 && (th->dest == htons(PORT_SMB) || th->dest == htons(PORT_FTP) \
				|| (th->dest >= htons(PORT_FTP_MIN) && th->dest <= htons(PORT_FTP_MAX))))
				return 1;
			else
				return 0;
		}
	}
	return 0;
}
EXPORT_SYMBOL(smb_nf_pre_routing_hook);

int smb_nf_local_out_hook(struct sk_buff *skb)
{
	if (static_branch_unlikely(&lookup_lan_inf_needed))
	{
		return 0;
	}
	struct iphdr *iph = ip_hdr(skb);
	if ((IPPROTO_TCP == iph->protocol) && (iph->saddr == lan_ifa->ifa_local)) {
		struct tcphdr *th = tcp_hdr(skb);
		if (th->syn == 0 && (th->source == htons(PORT_SMB) || th->source == htons(PORT_FTP) \
			|| (th->source >= htons(PORT_FTP_MIN) && th->source <= htons(PORT_FTP_MAX))))
{
			return 1;
}
		else
			return 0;
	}
	return 0;
}
EXPORT_SYMBOL(smb_nf_local_out_hook);

int smb_nf_post_routing_hook(struct sk_buff *skb)
{
	if (static_branch_unlikely(&lookup_lan_inf_needed))
		return 0;
	if (skb->protocol == htons(ETH_P_IP)) {
		struct iphdr *iph = ip_hdr(skb);
		if ((IPPROTO_TCP == iph->protocol) && (iph->saddr == lan_ifa->ifa_local)) {
			struct tcphdr *th = tcp_hdr(skb);
			if (th->syn == 0 && (th->source == htons(PORT_SMB) || th->source == htons(PORT_FTP) \
				|| (th->source >= htons(PORT_FTP_MIN) && th->source <= htons(PORT_FTP_MAX))))
				return 1;
			else
				return 0;
		}
	}
	return 0;
}
EXPORT_SYMBOL(smb_nf_post_routing_hook);
