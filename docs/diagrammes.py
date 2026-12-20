"""Génère la documentation UML avec Python 3 et Pycairo."""
from pathlib import Path
import math
import cairo
out = Path(__file__).resolve().parent
W,H=1440,960
pdf=cairo.PDFSurface(str(out/'ChronoProjet-UML.pdf'),1080,720)
ink='14283F'; grey='455B72'; blue='225AB5'; green='00755D'; violet='7043AE'; ochre='98490D'
colors={'Vue':blue,'Modèle':green,'Contrôleur':violet,'Service':ochre,'Qt':grey,'Assemblage':ink}
def color(v):
    c.set_source_rgb(*(int(v[n:n+2],16)/255 for n in (0,2,4)))
def rect(x,y,w,h,k):
    color(k); c.rectangle(x,y,w,h); c.fill()
def text(x,y,s,size=17,k=ink,b=False,center=False,mono=False):
    c.select_font_face('DejaVu Sans Mono' if mono else 'DejaVu Sans',0,int(b))
    c.set_font_size(size);width=c.text_extents(s).x_advance
    color(k);c.move_to(x-width/2 if center else x,y);c.show_text(s)
    return width
def box(x,y,w,name,role,rows,base=''):
    k=colors[role];h=64+24*len(rows)
    rect(x,y,w,h,'FFFFFF');rect(x,y,w,54,k)
    text(x+13,y+17,base or role,13,'FFFFFF',True)
    assert text(x+13,y+42,name,21,'FFFFFF',True)<w-18,name
    for i,r in enumerate(rows):
        if i and r.startswith('+ ') and rows[i-1].startswith('- '):rect(x,y+57+i*24,w,1,'D2DFE9')
        assert text(x+12,y+76+24*i,r,15,ink,mono=True)<w-16,r
    color(k);c.set_line_width(1.4);c.rectangle(x,y,w,h);c.stroke()
def path(points,fill=False):
    c.move_to(*points[0])
    for p in points[1:]:c.line_to(*p)
    if fill:c.close_path();c.fill()
    else:c.stroke()
def link(points,kind='ref'):
    c.set_line_width(2);color(grey)
    if kind=='use':c.set_dash([7,5])
    path(points);c.set_dash([])
    x,y=points[0] if kind=='part' else points[-1]
    a,b=points[1] if kind=='part' else points[-2]
    c.save();c.translate(x,y);c.rotate(math.atan2(b-y,a-x))
    if kind=='part':path([(0,0),(12,-6),(24,0),(12,6)],True)
    elif kind=='base':
        color('FFFFFF');path([(0,0),(16,-8),(16,8)],True);color(grey);path([(0,0),(16,-8),(16,8),(0,0)])
    else:path([(12,-6),(0,0),(12,6)])
    c.restore()
def note(x,y,s):text(x,y,s,15,grey,True)
def page(n,title,sub):
    rect(0,0,W,H,'F2F6FA')
    text(48,38,'CHRONOPROJET     /     UML     •     C++17 & Qt 6',16,blue,True)
    text(1315,38,f'0{n}   /   03',16,grey,True)
    text(46,84,title,36,ink,True)
    text(48,116,sub,19,grey)
    rect(48,864,1344,1,'C8D6E3')
    for x,t,k in [(48,'Composition','part'),(320,'Référence','ref'),(568,'Dépendance','use'),(843,'Héritage','base')]:
        link([(x,898),(x+47,898)],k);text(x+60,904,t,16,ink,True)
    text(1085,904,'+ public      − privé',17,ink,True)
    text(48,939,'Le losange indique le propriétaire. La flèche pointe vers la classe utilisée ou la classe de base. Seuls les membres utiles à la lecture sont affichés.',15,grey)
def block(y,title,lines):
    rect(48,y,1344,44+len(lines)*24,'E1EAF4')
    text(66,y+26,title,17,blue,True)
    for i,s in enumerate(lines):text(66,y+52+24*i,s,17)
def overview():
    page(1,'Qui pilote les trois onglets ?','main() charge un seul StorageManager, puis le transmet à Application qui construit la fenêtre, le chronomètre et les trois contrôleurs.')
    box(493,150,454,'Application','Assemblage',['+ window : MainWindow','+ watch : Stopwatch','+ history, projects, timer'],'Assemblage   •   struct C++')
    box(48,165,310,'MainWindow','Vue',['+ renderStatus()','+ markSaved()','+ beforeClose'],'Vue   •   QMainWindow')
    box(1082,165,310,'Stopwatch','Modèle',['+ start()   + pause()','+ elapsed()   + reset()','+ resumeFrom(ms)'])
    link([(493,215),(358,215)],'part');link([(947,215),(1082,215)],'part')
    for x,sy,k,name,rows in [(48,560,245,'ProjectController',['+ selected()','+ select(name)','+ render()']),(560,720,720,'HistoryController',['+ reload()','+ reset()','- applyFilter()']),(1062,880,1227,'TimerController',['+ recoverSession()','- finish()','- saveProgress()'])]:
        link([(sy,286),(sy,345),(k,345),(k,410)],'part')
        box(x,410,330 if x!=560 else 320,name,'Contrôleur',rows,'Contrôleur   •   QObject')
    link([(378,476),(560,476)]);note(405,464,'réinitialise')
    link([(1062,476),(880,476)]);note(912,464,'recharge')
    link([(1140,546),(1140,594),(204,594),(204,546)]);note(690,585,'lit le projet sélectionné')
    for x,name,rows in [(48,'ProjectsView',['+ confirmReset()','+ confirmRemoval()']),(560,'HistoryView',['+ showTotals()','+ chooseCsv()']),(1062,'HomeView',['+ tick(ms)','+ askRecovery()'])]:
        link([(x+48,546),(x+48,650)],'ref' if x==560 else 'use')
        box(x,650,320 if x==560 else 330,name,'Vue',rows,'Vue   •   QWidget')
    block(782,'Comment lire ce schéma',['MainWindow possède les trois pages via QStackedWidget. Les trois contrôleurs référencent la même fenêtre et le même stockage.'])
def timer():
    page(2,'De START à la sauvegarde','TimerController connecte les boutons aux actions du chronomètre. Il garde le projet et le début de session jusqu’à STOP.')
    box(48,167,355,'HomeView','Vue',['+ start, pauseButton, stop','+ render(active, paused)','+ tick(ms)','+ askRecovery(session)'])
    box(525,167,390,'TimerController','Contrôleur',['- watch : Stopwatch&','- current : Session','- autosave : AutoSaveService','- refresh : QTimer','- run()','- saveProgress()','- finish()','+ recoverSession()'])
    box(1037,167,355,'Stopwatch','Modèle',['- clock : QElapsedTimer','- accumulated : qint64','- suspended : bool','+ start()   + pause()','+ resumeFrom(ms)','+ elapsed()   + reset()'])
    link([(525,240),(403,240)],'use');note(418,228,'50 ms')
    link([(915,240),(1037,240)]);note(932,228,'mesure')
    box(48,495,355,'AutoSaveService','Service',['- interval : QTimer','- store : StorageManager&','+ start()   + stop()','+ save(session, paused)'])
    box(525,495,390,'StorageManager','Service',['- names : QStringList','- records : QList<Session>','- pending : optional<Session>','+ load()   + resetAll()','+ checkpoint(session)','+ append(session)','+ interrupted()'])
    box(1037,495,355,'Session','Modèle',['+ start : QDateTime','+ project : QString','+ milliseconds : qint64'],'Modèle   •   struct C++')
    link([(525,374),(228,374),(228,495)],'part');note(242,410,'toutes les 5 secondes')
    link([(403,575),(525,575)]);note(411,561,'sauvegarde')
    link([(720,423),(720,495)]);note(737,464,'STOP ou fermeture')
    link([(915,397),(1207,397),(1207,495)],'part');note(1219,449,'1 en cours')
    link([(915,535),(1037,535)],'part');note(947,524,'0..*')
    link([(915,613),(1037,613)],'part');note(947,602,'0..1')
    block(761,'Une session, deux états dans data.json',['pending contient la dernière sauvegarde récupérable. À l’arrêt, append() ajoute la session à sessions et efface pending en une écriture.','La pause fige le temps et déclenche une sauvegarde immédiate. À la reprise, seules les périodes actives sont additionnées.'])
def history():
    page(3,'De l’historique au fichier CSV','Le modèle présente les sessions dans l’ordre inverse de leur enregistrement. Le filtre retient la date locale de début et le projet choisi.')
    box(48,155,357,'HistoryView','Vue',['+ table : QTableView*','+ singleDate : QDateEdit*','+ render(lignes, total)','+ showTotals(totals, …)'])
    box(515,155,410,'HistoryController','Contrôleur',['- model : HistoryModel','- filter : HistoryFilter','- store : const StorageManager&','+ reload()   + reset()','- applyFilter()'])
    box(1035,155,357,'StorageManager','Service',['+ sessions() : QList<Session>','+ projects() : QStringList','+ addProject(name)','+ removeProject(index)'])
    link([(515,235),(405,235)]);link([(925,235),(1035,235)]);note(936,221,'lecture')
    box(48,433,357,'HistoryFilter','Modèle',['- day : QDate','- project : QString','+ select(date, name)','+ selection() : QList<Session>'])
    box(515,433,410,'HistoryModel','Modèle',['- records : QList<Session>','+ reload(sessions)','+ data(index, role)','+ totalsFor(sessions) : ProjectTotals'])
    box(1035,433,357,'CsvExporter','Service',['exportCsv(path, sessions)','exportTotalsCsv(path, totals)'],'Service   •   espace de noms')
    link([(596,339),(596,383),(320,383),(320,433)],'part')
    link([(720,339),(720,433)],'part')
    link([(851,339),(851,383),(1200,383),(1200,433)],'use')
    link([(139,315),(139,433)],'use');note(153,357,'affiche')
    link([(405,516),(515,516)]);note(423,505,'source')
    box(48,662,357,'QSortFilterProxyModel','Qt',[])
    box(515,662,410,'QAbstractTableModel','Qt',[])
    link([(218,593),(218,662)],'base');link([(720,593),(720,662)],'base')
    box(1035,610,357,'ProjectTotals','Modèle',['+ byProject : QMap<QString,qint64>','+ total : qint64'],'Modèle   •   struct C++')
    link([(1200,545),(1200,610)],'use');link([(925,563),(980,563),(980,670),(1035,670)],'use')
    block(754,'Pourquoi les totaux et le tableau concordent',['Le contrôleur utilise la même sélection pour le tableau, le cumul et les deux exports. Les durées sont additionnées avant le formatage.','Session conserve le nom du projet. Supprimer un projet de la liste ne supprime donc pas ses sessions.'])
for n,draw in enumerate([overview,timer,history],1):
    c=cairo.Context(pdf); c.scale(.75,.75);draw();c.show_page()
    surface=cairo.ImageSurface(cairo.FORMAT_RGB24,W,H)
    c=cairo.Context(surface);draw();surface.write_to_png(str(out/f'uml-{n}.png'))
pdf.finish()
