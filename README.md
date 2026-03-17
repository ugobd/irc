*This project has been created as part of the 42 curriculum by 😎​ thphilip, 🤡 ugbrouar, 🫪 maregnie.*

# 🖥️ ft_irc

## 📝 Description:

### 🌐 Internet Relay Chat

**ft_irc** is a project macking part of the 6th level out of 7 of the 42 curriculum, being with **webbserv**. these projects aim to teach 42 students clients-server communication in c++. **IRC** stand for Internet Relay Chat, it's a communication protocol using 1 or more servers as a chatting groups to which clients can join and discuss. This protocol use **internet** as communication system, which means it should be instantaneous and can be also used as file transfer. IRC clients don't need a account to join, they just need to set a nickname, a username and the password.

The **objectifs** of the project are:
- developping an IRC server in c++std 98, with a connection port and a password.
- being able to connect users with the protocol TCP/IP, **user shouldn't be IRC client**.
- being able to handle **multy-clients conection**.
- being able to handle **channels**.
- (bonus) being able to handle **file transfer**.
- (bonus) having a **bot** on the server.


## 📝 Instruction:

### 1.start the server
To use our irc server you have to, like all other 42 project, start with a:
```bash
make
```

This will create all object and the executable `ircserv` that we will use, the declaration is made as follow:
```bash
./ircserv <port> <password>
```
- the **port** must be between 1024 and 65535!
- the password can be anything, but we recommand something small.

for example:
```bash
./ircserv 1024 1234
```

Now that the server is created and running, we can connect users:


### 2.NetCat users
To connect to your server, you can use **netcat** witch is a bash command that create an irc client and connect it to the port that you give him. `nc` works like this:
```bash
nc -C <IP_adress> <port>
```
- the IP adress is the one you use, because the server is on the same pc as you, you can use **localhost**, otherwise our IP is **127.0.0.1**.
- the port is the port you set when creating the server.

so with our example it give us:
```bash
nc -C localhost 1024
```

Once you've done that you have to register, witch mean you need to set your username, your nickname and most importatly the passsword.
to set thos information you have these command:
```bash
USER <username>
NICK <nickname>
PASS <password>
```
- `USER` set your username, which is your name, it will be mostly hiden and can be changed.
- `NICK` set your nickname, which is the name everyone can see, it cannot be the same as someone else's but can be changed too.
- `PASS` check if you have the right password, the password must be the one use at the creation of the server, if you know it...

that give us:
```bash
USER bob
NICK xx_terminabob_xx
PASS 1234
```
also you can leave the server at any moment with:
```bash
QUIT
```
with that being set we are now register and we can use all the command given by the server!


### 3.server command
In our server we have channels you can creat them, join them, modify them and leave them:
```bash
JOIN #<channel>
```
`JOIN` allow you to create a channel and makes you operator of it.
If the channel already exist he tries to join it.
If the channel is private an invitation from members is needed.
If the channel limit is reach you cannot join.
If the channel has a password you must give it like this:
```bash
JOIN #<channel> <password>
```
a channel can be private and need a password, which mean an invitation and the password maybe asked to join the channel.


once you join a channel as a member you can use:
```bash
PRIVMSG #<channel> :<message>
```
`PRIVMSG` allow you to send messages to the channel, and every member can see it.
`PRIVMSG` also allow you to send a private message to an other registered client like this:
```bash
PRIVMSG <client_nickname> :<message>
```


`TOPIC` allow you to see and change the topic:
```bash
TOPIC #<channel>
TOPIC #<channel> <new_topic>
```
if the topic is private you can see it but only operators can change it.
```bash
INVITE <client_nickname> #<channel>
```
`INVITE` send an invitation to join the channel to the given client. This invitation is necessary if the channel is private but also work if the channel is public. When the client get the invitation he just need to use `JOIN` to join the channel (a password can be necessary).
```bash
KICK #<channel> <member_nickname>
```
`KICK` work only if the client who uses it is operator of the channel.
If it's the case the member is kicked.
If the member kicked was operator and join back, he will still be operator.
```bash
MODE #<channel> <+/-><mode> [argument]
```
`MODE` work only if the client who uses it is operator of the channel.
the modes are:
- `i` set the channel to private (`+i`) or public (`-i`).
- `t` set the channel topic to private (`+t`) or public (`-t`).
- `k` set the password (`+k <password>`) or remove it (`-k`).
- `o` set (`+o <member_nickname>`) or remove (`-o <member_nickname>`) to the given member his operator status.
- `l` set the limit (`+l <limit>`) or remove it (`-l`).

only one mode can be set a the time, that give us something like this:
```bash
MODE #<channel> +i
MODE #<channel> +t
MODE #<channel> +k 1234
MODE #<channel> +o xx_patricktheboss_xx
MODE #<channel> +l 42
```
and finaly we have:
```bash
PART #<channel>
```
`PART` leave the given channel... so at the end we have:
```bash
JOIN #general
MODE #general +i
INVITE xx_patricktheboss_xx #general
PRIVMSG #general :hello bro
PART #general
```
but the messages that the server give back are incomprehensible.

### 4.server response
the server resposes are kinda strange
```bash
:xx_terminabob_xx!bob@127.0.0.1 JOIN #general
:server 324 xx_terminabob_xx #general +i-l
```
but they are easy to understand when you know it.
- the first one is the client command, it's send to every one who need it and give all the necessary information, the sender nickname, username, IP and the command executed. The declaration is made like this:
```bash
:<sender_nickname>!<sender_username>@<sender_IP> <command>
```
- the second one is the server response to commands, it can be information but it's mostly errors, it's made like this:
```bash
:server <code> <sender_nickname> <information>
```
but those declaration are quite unreadable if only ther was something clearer

### 5.HexChat
**HexChat** is an application that work the same as NetCat, the difference is that it has a graphical interface. which make everything more readable, even his functioning is simplified. when you start hexchat clic on `add`, then `edit...`, on the new page that just open, change in the `server` section the `newserver/6697` with `127.0.0.1/<port>`, the port being the one you set when you start the server, after that uncheck everything and change the `nickname` and `username` with the one you want, then put the `password`. Clic on `close` then you can `Connect`, and will be automatically registered!


HexChat command fuction in a different way, instead of `JOIN #<channel>` you have to do:
```
/join #<channel>
```
and HexChat will send `JOIN #<channel>` to the server and will open the channel, if you want to send a message juste write it and HexChat will translate it in the server laguage. To do any other command just write in the channel:
```
/<command> <arguments>
```
and HexChat will automatically give the right command and channel to the server, the command must be in lower case, that give us for example:
```
/mode +l 42
/invite xx_patricktheboss_xx
/topic
```
and that it, now the fun part.

### 6.Bonus part
there are two bonuses, the first one is the file transfer and is manage automatically by **HexChat**, in any private conversation clic on `send`, chose the file you want to transfer, then chose the destination (because we are on the same pc it's the same destination), and clic on `save` and that send the file!


the second one is a bot, for that do:
```bash
make bonus
```
that give you `ircserv_bonus`. you can start the serv normally:
```bash
./ircserv_bonus 1024 1234
```
then connect with a `nc` or **HexChat** (nc is better to test the bot):
```bash
nc -C localhost 1024
```
and register:
```bash
USER bob
NICK xx_terminabob_xx
PASS 1234
```
and the magic begin when you join a channel:
```bash
JOIN #general
```
you can see that a bot has join the channel, this bot allow you to use 2 new command, the first one is:
```bash
SHREK #<channel>
```
or for HexChat:
```
/SHREK #<channel>
```
and the bot respond with a beautiful ascii art! And the second one is:
```bash
RURO #<channel>
```
or for HexChat:
```
/RURO #<channel>
```
and the bot will randomly kick someone from the channel, `RURO` stand for Russian Roulette. Are you brave enouth to do it even knowing it can kick you ?


## 🤖​ Resources​:
### Sources:
to accomplish this project we use:
- **Sockets**, for client-server communication, which are file descriptors that allow two processes to communicate with each other, whether on the same machine or over a network.
- To retrieve customer information, we use **poll**, which retrieves the information from a specified file descriptor, which allow us to get commands and messages from our clients.

to do our server we took our inspiration from a guide called **IRC Internet Relay Chat** on Medium, the link is bellow:
```
https://medium.com/@afatir.ahmedfatir/small-irc-server-ft-irc-42-network-7cee848de6f9
```
we create a class server containing everything needed to handle our server properly. It contains a vector of client which is an other class made mostly to stock their information. And finaly we create channels, for that a class was needed, it contains a vector of members, operators and guests, it also have all his information. The hard part about channels and commands in general was to find the right code for each situation and for that we use **IPrelax** which contains (almost) every code we needed:
```
http://www.iprelax.fr/irc/irc_rfcus6.php
```
we use **Chat GPT** to understand what the protocol needed to work (mostly client command and server responses). we also use it to debug our code and learn more about the new concepts related to the subject.
for our beautiful ascii shrek we use this site, because we know you want it:
```
https://www.asciiart.eu/image-to-ascii
```

### Task distribution:
**Ugo BROUARD:**
- He did a lot of **documentation** mostly about the creation of the server.
- He created the server using **poll**.
- He implement the **private message** system and test the file transfert.
- He did a lot of **debugging**, and correct some issue.
- He **clean** our code.

**Mathis REGNIER LEROY:**
- He did a lot of **documentation** mostly about the clients-server communication.
- He created the **client and server class**, and manage the **communication** between them.
- He also handle the **clients message recuperation**.
- He work on the **creation of the bot**.

**Thomas PHILIPPE:**
- He did the **channel class**.
- He handle the **client message** (`:<sender_nickname>!<sender_username>@<sender_IP> <command>`).
- He handle the **server responses** (`:server <code> <sender_nickname> <information>`) with all codes.
- He did the **client command** to register (`USER`, `NICK`, `PASS` and `QUIT`).
- He did the **channel command** (`JOIN`, `PRIVMSG` (channel only), `INVITE`, `KICK`, `TOPIC` and `MODE`).
- He did the **bot command** (`SHREK` and `RURO`)(he likes commands).
- He did this beautiful **README.md**.
